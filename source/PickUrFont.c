/* PickUrFont 0.2.6 — Native Windows font selection and reversible registry changes.
   빌드: 프로젝트 루트에서 BUILD_AND_RUN.cmd 실행. */
#if defined(PUF_CROSS_ABI) || defined(PUF_PORTABLE_BUILD)
#include "tests/win_abi.h"
#else
#define _WIN32_WINNT 0x0601
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <ktmw32.h>
#include <shlobj.h>
#include <uxtheme.h>
#include <vssym32.h>
#endif
#include "ids.h"
#include "font_download.h"
#include "ui_text.h"

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define MAX_FACE 32
#define SNAP_BYTES 1024
#define MISSING REG_NONE
static const WCHAR metricsPath[] = L"Control Panel\\Desktop\\WindowMetrics";
static const WCHAR aliasesPath[] = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\FontSubstitutes";
static const WCHAR fontsPath[] = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Fonts";
static const WCHAR backupPath[] = L"Software\\PickUrFont\\Native2\\Baseline";
static const WCHAR *const metrics[] = {L"CaptionFont", L"SmCaptionFont", L"MenuFont", L"StatusFont", L"MessageFont", L"IconFont"};
static const UiText *const labels[] = {&uiCaption, &uiSmallCaption, &uiMenu, &uiStatusMetric, &uiMessageMetric, &uiIconMetric};
static const WCHAR *const aliases[] = {L"Segoe UI", L"Segoe UI Variable"};
static const WCHAR sans[] = L"Noto Sans CJK KR", serif[] = L"Noto Serif CJK KR";

typedef struct { DWORD type, size; union { BYTE bytes[SNAP_BYTES]; WCHAR text[SNAP_BYTES/2]; LOGFONTW font; } data; } Value;
static Value before[6], after[6], checkValue;
static HFONT previewFont;
static HICON smallIcon, largeIcon;
static WCHAR selected[MAX_FACE], report[4096], note[1024], exePath[32768];
static BOOL elevated;
static DWORD metricCount(BOOL pc) { return pc ? (DWORD)COUNT(aliases) : (DWORD)COUNT(metrics); }
static const WCHAR *valueName(BOOL pc, DWORD i) { return pc ? aliases[i] : metrics[i]; }
static const WCHAR *targetPath(BOOL pc) { return pc ? aliasesPath : metricsPath; }
static HKEY rootKey(BOOL pc) { return pc ? HKEY_LOCAL_MACHINE : HKEY_CURRENT_USER; }
static SIZE_T length(const WCHAR *s) { SIZE_T n=0; while (s[n]) ++n; return n; }
static void append(WCHAR *out, SIZE_T cap, const WCHAR *s) {
    SIZE_T n=length(out);
    while (*s && n+1<cap) out[n++]=*s++;
    out[n]=0;
}
static void setText(WCHAR *out, SIZE_T cap, const WCHAR *s) { out[0]=0; append(out,cap,s); }
static BOOL equal(const WCHAR *a, const WCHAR *b) { return lstrcmpiW(a,b)==0; }
static void number(WCHAR *out,SIZE_T cap,DWORD x) {
    WCHAR digits[16]; DWORD n=0;
    do {digits[n++]=(WCHAR)(L'0'+x%10); x/=10;} while(x);
    while(n){WCHAR d[2]={digits[--n],0};append(out,cap,d);}
}
static BOOL sameValue(const Value *a,const Value *b) {
    DWORD i;
    if(a->type!=b->type || a->size!=b->size) return FALSE;
    for(i=0;i<a->size;i++) if(a->data.bytes[i]!=b->data.bytes[i]) return FALSE;
    return TRUE;
}
static BOOL terminated(const WCHAR *s,DWORD units) {
    DWORD i; for(i=0;i<units;i++) if(!s[i]) return TRUE;
    return FALSE;
}
static BOOL valid(const Value *v,BOOL pc) {
    DWORD i;
    if(v->type==MISSING) return v->size==0;
    if(!pc) return v->type==REG_BINARY && v->size==sizeof(LOGFONTW) && terminated(v->data.font.lfFaceName,MAX_FACE);
    if(v->type!=REG_SZ || v->size<2 || v->size%2 || v->size>SNAP_BYTES || v->data.text[v->size/2-1]) return FALSE;
    for(i=0;i+1<v->size/2;i++) if(!v->data.text[i]) return FALSE;
    return TRUE;
}
static LONG readValue(HKEY key,const WCHAR *name,BOOL pc,BOOL backup,Value *v) {
    LONG e;
    v->size=SNAP_BYTES;
    e=RegQueryValueExW(key,name,0,&v->type,v->data.bytes,&v->size);
    if(e==ERROR_FILE_NOT_FOUND && !backup) {v->type=MISSING;v->size=0;return 0;}
    if(e) return e;
    /* REG_NONE is a private on-disk marker only inside our snapshot. */
    if(!backup && v->type==MISSING) return ERROR_INVALID_DATA;
    return valid(v,pc) ? 0 : ERROR_INVALID_DATA;
}
static LONG storeValue(HKEY key,const WCHAR *name,const Value *v,BOOL backup) {
    LONG e;
    if(backup || v->type!=MISSING) return RegSetValueExW(key,name,0,v->type,v->data.bytes,v->size);
    e=RegDeleteValueW(key,name); return e==ERROR_FILE_NOT_FOUND ? 0 : e;
}
static void chooseValue(BOOL pc,DWORD index,const WCHAR *face,const Value *old,Value *v) {
    *v=*old;
    if(pc) {
        if(equal(face,aliases[index])) {v->type=MISSING;v->size=0;return;}
        v->type=REG_SZ;v->size=(DWORD)((length(face)+1)*sizeof(WCHAR));setText(v->data.text,COUNT(v->data.text),face);
    } else if(old->type!=MISSING) {
        DWORD i; for(i=0;i<MAX_FACE;i++) v->data.font.lfFaceName[i]=0;
        setText(v->data.font.lfFaceName,MAX_FACE,face);
    }
}
static LONG openKey(HKEY root,const WCHAR *path,REGSAM access,HKEY *key,HANDLE tx) {
    access|=KEY_WOW64_64KEY;
    return tx ? RegOpenKeyTransactedW(root,path,0,access,key,tx,0) : RegOpenKeyExW(root,path,0,access,key);
}
static LONG getMarker(HKEY key,BOOL *present) {
    DWORD data=0,type=0,size=sizeof(data);LONG e=RegQueryValueExW(key,L"Active",0,&type,(BYTE*)&data,&size);
    if(e==ERROR_FILE_NOT_FOUND) {*present=FALSE;return 0;}
    if(e) return e;
    if(type!=REG_DWORD || size!=sizeof(data) || data!=1) return ERROR_INVALID_DATA;
    *present=TRUE;return 0;
}
static BOOL hasBackup(BOOL pc) {
    HKEY k=0;BOOL present=FALSE;
    if(!openKey(rootKey(pc),backupPath,KEY_QUERY_VALUE,&k,0)) {getMarker(k,&present);RegCloseKey(k);}
    return present;
}
/* 모든 대상 값과 최초 백업을 하나의 레지스트리 트랜잭션 안에서 기록한다. */
typedef enum { APPLY_FONT, RESTORE_FONT, RESET_FONT } ChangeMode;
static LONG changeValues(BOOL pc, ChangeMode mode, const WCHAR *face, const LOGFONTW *defaults, BOOL *changed) {
    BOOL restore=(mode==RESTORE_FONT);
    HANDLE tx;HKEY target=0,backup=0;LONG e=0;DWORD i,one=1;
    BOOL active=FALSE,diff=FALSE;
    *changed=FALSE;
    tx=CreateTransaction(0,0,0,0,0,0,L"PickUrFont");
    if(tx==INVALID_HANDLE_VALUE) return (LONG)GetLastError();
    e=openKey(rootKey(pc),targetPath(pc),KEY_QUERY_VALUE|KEY_SET_VALUE,&target,tx);
    if(!e) e=RegCreateKeyTransactedW(rootKey(pc),backupPath,0,0,REG_OPTION_NON_VOLATILE,
        KEY_QUERY_VALUE|KEY_SET_VALUE|KEY_WOW64_64KEY,0,&backup,0,tx,0);
    if(!e) e=getMarker(backup,&active);
    if(!e && restore && !active) e=ERROR_FILE_NOT_FOUND;
    if(!e && pc && mode==APPLY_FONT && !equal(face,aliases[0]) && !equal(face,aliases[1])) {
        /* A replacement which itself redirects may create a chain or cycle. */
        e=readValue(target,face,TRUE,FALSE,&checkValue);
        if(!e && checkValue.type!=MISSING && checkValue.data.text[0]) e=ERROR_CIRCULAR_DEPENDENCY;
    }
    for(i=0;!e && i<metricCount(pc);i++) {
        const WCHAR *name=valueName(pc,i);
        e=readValue(target,name,pc,FALSE,&before[i]);
        if(!e && active) e=readValue(backup,name,pc,TRUE,&after[i]);
        if(!e && mode==APPLY_FONT) chooseValue(pc,i,face,&before[i],&after[i]);
        if(!e && mode==RESET_FONT) {
            if(pc) {after[i].type=MISSING;after[i].size=0;}
            else if(before[i].type==MISSING) {
                after[i].type=REG_BINARY;after[i].size=sizeof(LOGFONTW);after[i].data.font=defaults[i];
            } else chooseValue(FALSE,i,defaults[i].lfFaceName,&before[i],&after[i]);
        }
        if(!e && !sameValue(&before[i],&after[i])) diff=TRUE;
    }
    if(!e && (diff || restore)) {
        for(i=0;!e && i<metricCount(pc);i++) {
            const WCHAR *name=valueName(pc,i);
            if(!active) e=storeValue(backup,name,&before[i],TRUE);
            if(!e && !sameValue(&before[i],&after[i])) e=storeValue(target,name,&after[i],FALSE);
            if(!e) e=readValue(target,name,pc,FALSE,&checkValue);
            if(!e && !sameValue(&checkValue,&after[i])) e=ERROR_WRITE_FAULT;
        }
        if(!e && !active) e=RegSetValueExW(backup,L"Active",0,REG_DWORD,(BYTE*)&one,sizeof(one));
        if(!e && restore) e=RegDeleteValueW(backup,L"Active");
        if(!e) {if(!CommitTransaction(tx)) e=(LONG)GetLastError(); else *changed=diff;}
    }
    if(e || (!diff && !restore)) RollbackTransaction(tx);
    if(backup) RegCloseKey(backup);
    if(target) RegCloseKey(target);
    CloseHandle(tx);
    return e;
}
static LONG change(BOOL pc,BOOL restore,const WCHAR *face,BOOL *changed) {
    return changeValues(pc,restore ? RESTORE_FONT : APPLY_FONT,face,0,changed);
}
/* The profile's registry values and the interactive desktop's metrics can differ. */
typedef struct {NONCLIENTMETRICSW windows; LOGFONTW icon;} SessionFonts;
typedef enum {SESSION_MATCH, SESSION_CHANGED, SESSION_MISSING, SESSION_ERROR, SESSION_PARTIAL} SessionResult;
static LOGFONTW *sessionFace(SessionFonts *s,DWORD i) {
    switch(i) {
    case 0:return &s->windows.lfCaptionFont;
    case 1:return &s->windows.lfSmCaptionFont;
    case 2:return &s->windows.lfMenuFont;
    case 3:return &s->windows.lfStatusFont;
    case 4:return &s->windows.lfMessageFont;
    default:return &s->icon;
    }
}
static BOOL sessionRead(SessionFonts *s) {
    s->windows.cbSize=sizeof(s->windows);
    return SystemParametersInfoW(SPI_GETNONCLIENTMETRICS,sizeof(s->windows),&s->windows,0) &&
           SystemParametersInfoW(SPI_GETICONTITLELOGFONT,sizeof(s->icon),&s->icon,0);
}
static BOOL setGroup(SessionFonts *s,BOOL icon) {
    if(icon) return SystemParametersInfoW(SPI_SETICONTITLELOGFONT,sizeof(s->icon),&s->icon,0);
    return SystemParametersInfoW(SPI_SETNONCLIENTMETRICS,sizeof(s->windows),&s->windows,0);
}
static BOOL matches(SessionFonts *a,SessionFonts *b) {
    DWORD i;
    for(i=0;i<6;i++) if(!equal(sessionFace(a,i)->lfFaceName,sessionFace(b,i)->lfFaceName))return FALSE;
    return TRUE;
}
/* SPI writes are session-only. The profile and its original snapshot are managed by change(). */
static SessionResult syncSession(void) {
    SessionFonts old={0},wanted,now;Value saved;HKEY key=0;DWORD i,count=0;
    BOOL nonclient=FALSE,icon=FALSE,wroteWindows=FALSE,wroteIcon=FALSE,ok;
    LONG e;
    if(!sessionRead(&old))return SESSION_ERROR;
    wanted=old;
    e=openKey(HKEY_CURRENT_USER,metricsPath,KEY_QUERY_VALUE,&key,0);
    if(e) return SESSION_ERROR;
    for(i=0;i<COUNT(metrics);i++) {
        LOGFONTW *face=sessionFace(&wanted,i);
        e=readValue(key,metrics[i],FALSE,FALSE,&saved);
        if(e)break;
        if(saved.type==MISSING || !saved.data.font.lfFaceName[0])continue;
        ++count;
        if(equal(face->lfFaceName,saved.data.font.lfFaceName))continue;
        setText(face->lfFaceName,MAX_FACE,saved.data.font.lfFaceName);
        if(i==5)icon=TRUE;else nonclient=TRUE;
    }
    RegCloseKey(key);
    if(e)return SESSION_ERROR;
    if(!count)return SESSION_MISSING;
    if(!nonclient && !icon)return SESSION_MATCH;
    if(nonclient && !(wroteWindows=setGroup(&wanted,FALSE)))return SESSION_ERROR;
    if(icon)wroteIcon=setGroup(&wanted,TRUE);
    ok=(!icon || wroteIcon) && sessionRead(&now) && matches(&now,&wanted);
    if(!ok) {
        BOOL undone=TRUE;
        if(wroteIcon && !setGroup(&old,TRUE))undone=FALSE;
        if(wroteWindows && !setGroup(&old,FALSE))undone=FALSE;
        return undone && sessionRead(&now) && matches(&now,&old) ? SESSION_ERROR : SESSION_PARTIAL;
    }
    /* Receivers may refresh their own UI. A cached or custom font still belongs to its app. */
    if(nonclient)SendMessageTimeoutW(HWND_BROADCAST,WM_SETTINGCHANGE,SPI_SETNONCLIENTMETRICS,0,SMTO_ABORTIFHUNG,100,0);
    if(icon)SendMessageTimeoutW(HWND_BROADCAST,WM_SETTINGCHANGE,SPI_SETICONTITLELOGFONT,0,SMTO_ABORTIFHUNG,100,0);
    return SESSION_CHANGED;
}
static const WCHAR *sessionStatus(SessionResult result) {
    switch(result) {
    case SESSION_CHANGED:return ui(&uiSessionChanged);
    case SESSION_MATCH:return ui(&uiSessionMatch);
    case SESSION_MISSING:return ui(&uiSessionMissing);
    case SESSION_PARTIAL:return ui(&uiSessionPartial);
    default:return ui(&uiSessionFailed);
    }
}
static const WCHAR preferencePath[] = L"Software\\PickUrFont\\Preferences";
static BOOL preferredKorean(void) {
    HKEY key;
    DWORD value = 0, type = 0, bytes = sizeof(value);
    if (!RegOpenKeyExW(HKEY_CURRENT_USER, preferencePath, 0, KEY_QUERY_VALUE, &key)) {
        LONG error = RegQueryValueExW(key, L"KoreanUI", 0, &type, (BYTE *)&value, &bytes);
        RegCloseKey(key);
        if (!error && type == REG_DWORD && bytes == sizeof(value) && value <= 1) return value != 0;
    }
    return (GetUserDefaultUILanguage() & 0x3ff) == 0x12;
}
static LONG saveUiLanguage(void) {
    HKEY key;
    DWORD value = koreanUi ? 1 : 0;
    LONG error = RegCreateKeyExW(HKEY_CURRENT_USER, preferencePath, 0, 0, REG_OPTION_NON_VOLATILE,
                                 KEY_SET_VALUE, 0, &key, 0);
    if (error) return error;
    error = RegSetValueExW(key, L"KoreanUI", 0, REG_DWORD, (const BYTE *)&value, sizeof(value));
    RegCloseKey(key);
    return error;
}
static WORD uiLanguageId(void) { return koreanUi ? 0x0412 : 0x0409; }
static int uiMessage(HWND w, const WCHAR *message, const WCHAR *title, UINT flags) {
    return MessageBoxExW(w, message, title, flags, uiLanguageId());
}

static BOOL mappedFace(HDC dc,const WCHAR *request,WCHAR *result,int count) {
    LOGFONTW lf={0}; HFONT font;HGDIOBJ previous;BOOL ok=FALSE;
    if(!dc)return FALSE;
    lf.lfHeight=-16;lf.lfWeight=400;lf.lfCharSet=DEFAULT_CHARSET;
    setText(lf.lfFaceName,MAX_FACE,request);
    font=CreateFontIndirectW(&lf);
    if(!font)return FALSE;
    previous=SelectObject(dc,font);
    if(previous && previous!=(HGDIOBJ)(INT_PTR)-1) {
        ok=GetTextFaceW(dc,count,result)>0;
        SelectObject(dc,previous);
    }
    DeleteObject(font);return ok;
}
static void appendSession(HWND w) {
    SessionFonts s={0};HDC dc;WCHAR actual[96];DWORD i;
    append(report,COUNT(report),ui(&uiLiveHeading));
    if(sessionRead(&s)) {
        for(i=0;i<COUNT(metrics);i++){
            if(i)append(report,COUNT(report),L"  ·  ");
            append(report,COUNT(report),ui(labels[i]));append(report,COUNT(report),L" = ");
            append(report,COUNT(report),sessionFace(&s,i)->lfFaceName);
        }
    } else append(report,COUNT(report),ui(&uiReadError));
    dc=GetDC(w);
    append(report,COUNT(report),ui(&uiGdiHeading));
    for(i=0;i<COUNT(aliases);i++) {
        if(i)append(report,COUNT(report),L"  ·  ");
        append(report,COUNT(report),aliases[i]);append(report,COUNT(report),L" → ");
        append(report,COUNT(report),mappedFace(dc,aliases[i],actual,COUNT(actual)) ? actual : ui(&uiUnavailable));
    }
    if(dc)ReleaseDC(w,dc);
}

static void currentSettings(HWND w) {
    DWORD scope,i;
    report[0]=0;appendSession(w);
    for(scope=0;scope<2;scope++) {
        HKEY k=0;LONG error=openKey(rootKey(scope),targetPath(scope),KEY_QUERY_VALUE,&k,0);
        append(report,COUNT(report),scope ? ui(&uiMachineHeading) : ui(&uiUserHeading));
        for(i=0;i<metricCount(scope);i++) {
            LONG e=error ? error : readValue(k,valueName(scope,i),scope,FALSE,&checkValue);
            if(i) append(report,COUNT(report),L"  ·  ");
            append(report,COUNT(report),scope ? aliases[i] : ui(labels[i]));
            append(report,COUNT(report),L" = ");
            append(report,COUNT(report),e ? ui(&uiReadError) : checkValue.type==MISSING ? ui(&uiUnset) :
                scope ? checkValue.data.text : checkValue.data.font.lfFaceName);
        }
        if(k)RegCloseKey(k);
    }
    SetDlgItemTextW(w,CURRENT,report);
    EnableWindow(GetDlgItem(w,RESTORE_USER),hasBackup(FALSE));
    EnableWindow(GetDlgItem(w,RESTORE_PC),hasBackup(TRUE));
}
static void status(HWND w,const WCHAR *s) {SetDlgItemTextW(w,STATUS,s);}
static void showError(HWND w,const WCHAR *message,DWORD code) {
    WCHAR description[320];
    setText(note,COUNT(note),message);append(note,COUNT(note),ui(&uiWindowsError));
    number(note,COUNT(note),code);append(note,COUNT(note),L"  ");
    if(FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,0,code,uiLanguageId(),description,COUNT(description),0))
        append(note,COUNT(note),description);
    uiMessage(w,note,L"PickUrFont",MB_ICONERROR|MB_OK);
}
static int CALLBACK addFamily(const LOGFONTW *font,const TEXTMETRICW *tm,DWORD type,LPARAM param) {
    HWND combo=(HWND)param;const WCHAR *name=font->lfFaceName;
    (void)tm;(void)type;
    if(name[0] && name[0]!=L'@' && font->lfCharSet!=SYMBOL_CHARSET &&
       SendMessageW(combo,CB_FINDSTRINGEXACT,(WPARAM)-1,(LPARAM)name)==CB_ERR)
        SendMessageW(combo,CB_ADDSTRING,0,(LPARAM)name);
    return 1;
}
static void showSample(HWND w) {
    LOGFONTW lf={0};HFONT next;HDC dc;int dpi;
    LRESULT index=SendDlgItemMessageW(w,FAMILY,CB_GETCURSEL,0,0);
    LRESULT size=SendDlgItemMessageW(w,FAMILY,CB_GETLBTEXTLEN,(WPARAM)index,0);
    if(index==CB_ERR || size<1 || size>=MAX_FACE ||
       SendDlgItemMessageW(w,FAMILY,CB_GETLBTEXT,(WPARAM)index,(LPARAM)selected)==CB_ERR) {selected[0]=0;return;}
    dc=GetDC(w);dpi=GetDeviceCaps(dc,LOGPIXELSY);ReleaseDC(w,dc);
    lf.lfHeight=-MulDiv(16,dpi,72);lf.lfCharSet=DEFAULT_CHARSET;lf.lfWeight=400;
    setText(lf.lfFaceName,MAX_FACE,selected);
    next=CreateFontIndirectW(&lf);
    if(next) {
        SendDlgItemMessageW(w,SAMPLE,WM_SETFONT,(WPARAM)next,TRUE);
        if(previewFont)DeleteObject(previewFont);
        previewFont=next;
    }
}
static BOOL pick(HWND w,const WCHAR *name) {
    LRESULT ix;
    if(!name[0]) return FALSE;
    ix=SendDlgItemMessageW(w,FAMILY,CB_FINDSTRINGEXACT,(WPARAM)-1,(LPARAM)name);
    if(ix==CB_ERR) return FALSE;
    SendDlgItemMessageW(w,FAMILY,CB_SETCURSEL,(WPARAM)ix,0);showSample(w);return TRUE;
}
static void refresh(HWND w) {
    HWND combo=GetDlgItem(w,FAMILY);LOGFONTW filter={0};WCHAR was[MAX_FACE];HDC dc;HKEY k=0;
    setText(was,MAX_FACE,selected);
    SendMessageW(combo,WM_SETREDRAW,FALSE,0);SendMessageW(combo,CB_RESETCONTENT,0,0);
    filter.lfCharSet=DEFAULT_CHARSET;dc=GetDC(w);
    EnumFontFamiliesExW(dc,&filter,addFamily,(LPARAM)combo,0);ReleaseDC(w,dc);
    SendMessageW(combo,WM_SETREDRAW,TRUE,0);InvalidateRect(combo,0,TRUE);
    if(!was[0] && !openKey(HKEY_CURRENT_USER,metricsPath,KEY_QUERY_VALUE,&k,0)) {
        if(!readValue(k,L"MenuFont",FALSE,FALSE,&checkValue) && checkValue.type!=MISSING)
            setText(was,MAX_FACE,checkValue.data.font.lfFaceName);
        RegCloseKey(k);
    }
    if(!pick(w,was) && !pick(w,serif) && !pick(w,sans) && !pick(w,L"Segoe UI")) {
        SendMessageW(combo,CB_SETCURSEL,0,0);showSample(w);
    }
    currentSettings(w);
}
static BOOL absoluteExe(void) {
    DWORD n=GetModuleFileNameW(0,exePath,COUNT(exePath));
    return n>0 && n<COUNT(exePath)-48;
}
static BOOL openBundled(HWND w,const WCHAR *folder,const WCHAR *fileName) {
    SIZE_T n;
    if(!absoluteExe()) {showError(w,ui(&uiExePathError),ERROR_PATH_NOT_FOUND);return FALSE;}
    n=length(exePath);while(n && exePath[n-1]!=L'\\') --n;
    exePath[n]=0;append(exePath,COUNT(exePath),folder);
    if(fileName) {append(exePath,COUNT(exePath),L"\\");append(exePath,COUNT(exePath),fileName);}
    if((INT_PTR)ShellExecuteW(w,L"open",exePath,0,0,SW_SHOWNORMAL)<=32) {
        showError(w,ui(&uiExtractZip),ERROR_PATH_NOT_FOUND);return FALSE;
    }
    return TRUE;
}
static void openFonts(HWND w,const WCHAR *fileName) {
    if(openBundled(w,L"fonts",fileName))
        status(w,ui(&uiInstallHint));
}
static void chromeProfile(HWND w) {
    if(!openBundled(w,L"chrome-profile",0)) return;
    uiMessage(w,ui(&uiChromeHelp),
        ui(&uiChromeHelpTitle),MB_OK|MB_ICONINFORMATION);
}
static void startStyle(HWND w) {
    if(!selected[0]) {status(w,ui(&uiChooseInstalled));return;}
    setText(note,COUNT(note),ui(&uiWindhawkFirst));
    append(note,COUNT(note),selected);
    append(note,COUNT(note),ui(&uiWindhawkSecond));
    uiMessage(w,note,ui(&uiWindhawkTitle),MB_OK|MB_ICONINFORMATION);
}
/* Installed font names may group TTC families with '&' and a style/type suffix. */
static BOOL familyInRegistration(const WCHAR *reg,const WCHAR *face) {
    const WCHAR *p=reg;SIZE_T wanted=length(face);
    while(*p) {
        const WCHAR *start,*end;
        while(*p==L' ')++p;
        start=p;
        while(*p && *p!=L'&' && *p!=L'(')++p;
        end=p;while(end>start && end[-1]==L' ')--end;
        if((SIZE_T)(end-start)>=wanted && CompareStringOrdinal(start,(int)wanted,face,(int)wanted,TRUE)==CSTR_EQUAL) {
            const WCHAR *suffix=start+wanted;
            static const WCHAR *const regularStyles[]={L"Regular",L"Normal",L"Book",L"Roman"};
            SIZE_T i;
            if(suffix==end) return TRUE;
            if(*suffix==L' ') {
                while(suffix<end && *suffix==L' ')++suffix;
                for(i=0;i<COUNT(regularStyles);i++) {
                    int n=(int)(end-suffix);
                    if(n==(int)length(regularStyles[i]) && CompareStringOrdinal(suffix,n,regularStyles[i],n,TRUE)==CSTR_EQUAL) return TRUE;
                }
            }
        }
        if(*p!=L'&') break;
        ++p;
    }
    return FALSE;
}
static BOOL installedForAll(const WCHAR *face) {
    HKEY key=0;DWORD i;BOOL found=FALSE;
    static WCHAR regName[16384],fontFile[32768],physical[32768];
    if(openKey(HKEY_LOCAL_MACHINE,fontsPath,KEY_QUERY_VALUE,&key,0)) return FALSE;
    for(i=0;!found;i++) {
        DWORD n=COUNT(regName),size=sizeof(fontFile),type=0,attr;LONG e;
        e=RegEnumValueW(key,i,regName,&n,0,&type,(BYTE*)fontFile,&size);
        if(e==ERROR_NO_MORE_ITEMS) break;
        if(e==ERROR_MORE_DATA) continue;
        if(e) break;
        if(type!=REG_SZ || size<4 || size%2 || size>sizeof(fontFile) || fontFile[size/2-1]!=0 || !familyInRegistration(regName,face)) continue;
        if((fontFile[0] && fontFile[1]==L':') || fontFile[0]==L'\\') setText(physical,COUNT(physical),fontFile);
        else {
            DWORD len=GetWindowsDirectoryW(physical,COUNT(physical));
            if(!len || len+length(fontFile)+9>=COUNT(physical)) continue;
            append(physical,COUNT(physical),L"\\Fonts\\");append(physical,COUNT(physical),fontFile);
        }
        attr=GetFileAttributesW(physical);
        found=(attr!=INVALID_FILE_ATTRIBUTES && !(attr&FILE_ATTRIBUTE_DIRECTORY));
    }
    RegCloseKey(key);return found;
}
static void doAction(HWND w,BOOL pc,BOOL restore) {
    LONG e;BOOL changed;int answer;
    if(pc && !elevated) {
        answer=uiMessage(w,ui(&uiAdminPrompt),ui(&uiAdminTitle),MB_OKCANCEL|MB_ICONINFORMATION);
        if(answer==IDOK && absoluteExe() && (INT_PTR)ShellExecuteW(w,L"runas",exePath,koreanUi ? L"--ui-ko" : L"--ui-en",0,SW_SHOWNORMAL)<=32)
            status(w,ui(&uiAdminNotOpened));
        return;
    }
    if(!restore && !selected[0]) {status(w,ui(&uiChooseInstalled));return;}
    if(pc && !restore && !installedForAll(selected)) {
        uiMessage(w,ui(&uiAllUsersRequired),ui(&uiAllUsersTitle),MB_OK|MB_ICONINFORMATION);return;
    }
    setText(note,COUNT(note),pc ? ui(&uiTargetPC) : ui(&uiTargetUser));
    if(restore) append(note,COUNT(note),ui(&uiRestorePrompt));
    else {
        append(note,COUNT(note),ui(&uiSelectedFont));append(note,COUNT(note),selected);
        append(note,COUNT(note),ui(&uiApplyPrompt));
    }
    if(uiMessage(w,note,L"PickUrFont",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES) return;
    e=change(pc,restore,selected,&changed);
    if(e) showError(w,ui(&uiChangeError),e);
    else if(!pc) {
        setText(note,COUNT(note),restore ? ui(&uiUserRestored) : ui(&uiUserSaved));
        append(note,COUNT(note),sessionStatus(syncSession()));status(w,note);
    } else status(w,changed ? ui(&uiMachineSaved) :
                              ui(&uiMachineMatch));
    currentSettings(w);
}
static HANDLE downloadThread;
static DownloadJob fontJob;
static BOOL closeAfterDownload;
static DWORD downloadPercent;
static const CatalogFont *awaitingInstall;
static const CatalogFont *catalogSelection(HWND w) {
    LRESULT i=SendDlgItemMessageW(w,CATALOG,CB_GETCURSEL,0,0);
    return i>=0 && i<FONT_CATALOG_COUNT ? &fontCatalog[i] : 0;
}
static BOOL pickCatalog(HWND w,const CatalogFont *font) {
    return pick(w,font->family) || (font->localFamily && pick(w,font->localFamily));
}
static void catalogLabel(HWND w,const CatalogFont *font) {
    SetDlgItemTextW(w,GET_FONT,font && !font->url ? ui(&uiFontSettings) : ui(&uiDownload));
}
static void cancelDownload(HWND w) {
    if(!downloadThread)return;
    SetEvent(fontJob.cancel);EnableWindow(GetDlgItem(w,GET_FONT),FALSE);
    status(w,ui(&uiCancelling));
}
static void startDownload(HWND w) {
    const CatalogFont *font=catalogSelection(w);
    if(downloadThread){cancelDownload(w);return;}
    if(!font)return;
    if(!font->url) {
        if((INT_PTR)ShellExecuteW(w,L"open",L"ms-settings:fonts",0,0,SW_SHOWNORMAL)<=32)
            showError(w,ui(&uiFontSettingsError),GetLastError());
        else status(w,ui(&uiWindowsFontHint));
        return;
    }
    downloadPercent=0;
    fontJob.font=font;fontJob.window=w;fontJob.httpStatus=0;fontJob.error=0;fontJob.path[0]=0;
    fontJob.cancel=CreateEventW(0,TRUE,FALSE,0);
    if(fontJob.cancel) downloadThread=CreateThread(0,0,downloadFont,&fontJob,0,0);
    if(!downloadThread) {
        DWORD error=GetLastError();
        if(fontJob.cancel)CloseHandle(fontJob.cancel);
        showError(w,ui(&uiDownloadStartError),error);return;
    }
    EnableWindow(GetDlgItem(w,CATALOG),FALSE);SetDlgItemTextW(w,GET_FONT,ui(&uiCancelDownload));
    status(w,ui(&uiCheckingDownload));
}
static void finishDownload(HWND w) {
    WCHAR viewer[MAX_PATH],arg[MAX_PATH+3];
    DWORD n;
    if(!downloadThread)return;
    WaitForSingleObject(downloadThread,INFINITE);
    CloseHandle(downloadThread);downloadThread=0;
    if(WaitForSingleObject(fontJob.cancel,0)==WAIT_OBJECT_0)fontJob.error=ERROR_CANCELLED;
    CloseHandle(fontJob.cancel);fontJob.cancel=0;
    if(closeAfterDownload){EndDialog(w,0);return;}
    EnableWindow(GetDlgItem(w,CATALOG),TRUE);EnableWindow(GetDlgItem(w,GET_FONT),TRUE);
    catalogLabel(w,catalogSelection(w));
    if(fontJob.error==ERROR_CANCELLED){status(w,ui(&uiCancelled));return;}
    if(fontJob.error) {
        WCHAR message[160];
        setText(message,COUNT(message),fontJob.error==ERROR_INVALID_DATA ?
            ui(&uiHashError) : ui(&uiPrepareError));
        if(fontJob.httpStatus && fontJob.httpStatus!=200){append(message,COUNT(message),L" HTTP ");number(message,COUNT(message),fontJob.httpStatus);}
        status(w,message);showError(w,message,fontJob.error);return;
    }
    n=GetSystemDirectoryW(viewer,COUNT(viewer));
    if(!n || n+14>=COUNT(viewer)) {showError(w,ui(&uiViewerError),ERROR_PATH_NOT_FOUND);return;}
    append(viewer,COUNT(viewer),L"\\fontview.exe");
    setText(arg,COUNT(arg),L"\"");append(arg,COUNT(arg),fontJob.path);append(arg,COUNT(arg),L"\"");
    if((INT_PTR)ShellExecuteW(w,L"open",viewer,arg,0,SW_SHOWNORMAL)<=32) {
        setText(note,COUNT(note),ui(&uiFileSaved));
        append(note,COUNT(note),fontJob.path);uiMessage(w,note,ui(&uiFontDownloadTitle),MB_OK|MB_ICONINFORMATION);
    } else status(w,ui(&uiInstallVerified));
    awaitingInstall=fontJob.font;
}
static void refreshFonts(HWND w) {
    refresh(w);
    if(awaitingInstall && pickCatalog(w,awaitingInstall)) {
        awaitingInstall=0;status(w,ui(&uiInstalledChooseScope));
    }
}
static void closeWindow(HWND w) {
    if(downloadThread){closeAfterDownload=TRUE;cancelDownload(w);}
    else EndDialog(w,0);
}

/* Machine changes are the only operation in the elevated helper. HKCU stays
   with the caller, even when UAC requires a different administrator account. */
static LONG machineRules(BOOL *present) {
    HKEY key=0;Value v;DWORD i;
    LONG e=openKey(HKEY_LOCAL_MACHINE,aliasesPath,KEY_QUERY_VALUE,&key,0);
    *present=FALSE;
    if(e==ERROR_FILE_NOT_FOUND)return 0;
    if(e)return e;
    for(i=0;!e && i<COUNT(aliases);i++){
        e=readValue(key,aliases[i],TRUE,FALSE,&v);
        if(!e && v.type!=MISSING)*present=TRUE;
    }
    RegCloseKey(key);return e;
}
static LONG resetMachine(void) {
    BOOL active,changed;LONG e=machineRules(&active);
    if(e || !active)return e;
    return changeValues(TRUE,RESET_FONT,0,0,&changed);
}
static LONG resetMachineAsAdmin(HWND w) {
    SHELLEXECUTEINFOW info={0};DWORD code=ERROR_GEN_FAILURE;
    if(elevated)return resetMachine();
    if(!absoluteExe())return ERROR_PATH_NOT_FOUND;
    info.cbSize=sizeof(info);info.fMask=SEE_MASK_NOCLOSEPROCESS;info.hwnd=w;
    info.lpVerb=L"runas";info.lpFile=exePath;info.lpParameters=L"--reset-machine-fonts";
    info.nShow=SW_SHOWNORMAL;
    if(!ShellExecuteExW(&info))return (LONG)GetLastError();
    if(!info.hProcess)return ERROR_GEN_FAILURE;
    if(WaitForSingleObject(info.hProcess,INFINITE)!=WAIT_OBJECT_0 || !GetExitCodeProcess(info.hProcess,&code))code=GetLastError();
    CloseHandle(info.hProcess);return (LONG)code;
}
static BOOL themeDefaults(HWND w,LOGFONTW *out,BOOL *fallback) {
    static const int ids[]={TMT_CAPTIONFONT,TMT_SMALLCAPTIONFONT,TMT_MENUFONT,TMT_STATUSFONT,TMT_MSGBOXFONT,TMT_ICONTITLEFONT};
    HTHEME theme=OpenThemeData(w,L"WINDOW");
    SessionFonts current={0};DWORD i;BOOL haveSession=FALSE,ok=TRUE;
    *fallback=FALSE;
    for(i=0;i<COUNT(ids);i++) {
        if(theme && GetThemeSysFont(theme,ids[i],&out[i])==0 && terminated(out[i].lfFaceName,MAX_FACE) && out[i].lfFaceName[0])continue;
        if(!haveSession && !(haveSession=sessionRead(&current))) {ok=FALSE;break;}
        out[i]=*sessionFace(&current,i);
        setText(out[i].lfFaceName,MAX_FACE,(GetUserDefaultUILanguage() & 0x3ff)==0x12 ? L"맑은 고딕" : L"Segoe UI");
        *fallback=TRUE;
    }
    if(theme)CloseThemeData(theme);
    return ok;
}
static void resetWindows(HWND w) {
    LOGFONTW defs[6];BOOL pc=FALSE,fallback=FALSE,changed;DWORD i;
    LONG e=machineRules(&pc);
    if(e){showError(w,ui(&uiReadRulesError),e);return;}
    if(!themeDefaults(w,defs,&fallback)) {status(w,ui(&uiReadDefaultsError));return;}
    setText(note,COUNT(note),ui(&uiResetPrompt));
    if(fallback)append(note,COUNT(note),ui(&uiResetFallback));
    for(i=0;i<COUNT(metrics);i++){
        append(note,COUNT(note),L"\r\n");append(note,COUNT(note),ui(labels[i]));append(note,COUNT(note),L" → ");append(note,COUNT(note),defs[i].lfFaceName);
    }
    if(pc)append(note,COUNT(note),ui(&uiResetMachineNote));
    append(note,COUNT(note),ui(&uiResetBackupNote));
    if(uiMessage(w,note,ui(&uiResetTitle),MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES)return;
    if(pc && (e=resetMachineAsAdmin(w))!=0){
        if(e==ERROR_CANCELLED)status(w,ui(&uiResetCancelled));
        else showError(w,ui(&uiResetMachineError),e);
        currentSettings(w);return;
    }
    e=changeValues(FALSE,RESET_FONT,0,defs,&changed);
    if(e){showError(w,pc ? ui(&uiResetPartial) : ui(&uiResetAccountError),e);currentSettings(w);return;}
    refresh(w);pick(w,defs[2].lfFaceName);
    setText(note,COUNT(note),ui(&uiDefaultsSaved));append(note,COUNT(note),sessionStatus(syncSession()));
    status(w,note);currentSettings(w);
}

static const WCHAR *catalogName(const CatalogFont *font) {
    return koreanUi && font->koreanLabel ? font->koreanLabel : font->label;
}
static void showDownloadProgress(HWND w) {
    setText(note, COUNT(note), catalogName(fontJob.font));
    append(note, COUNT(note), ui(&uiDownloading));
    number(note, COUNT(note), downloadPercent);
    append(note, COUNT(note), L"%");
    status(w, note);
}
static void translateWindow(HWND w) {
    static const struct { int id; const UiText *label; } controls[] = {
        {SETTINGS_LABEL, &uiSettings},
        {SYNC_SESSION, &uiSync},
        {FAMILY_LABEL, &uiFamilies},
        {REFRESH, &uiRefresh},
        {INSTALL, &uiOpenFonts},
        {CATALOG_LABEL, &uiCatalog},
        {USER_LABEL, &uiAccountScope},
        {APPLY_USER, &uiApplyAccount},
        {RESTORE_USER, &uiRestoreAccount},
        {MACHINE_LABEL, &uiMachineScope},
        {APPLY_PC, &uiSaveMachine},
        {RESTORE_PC, &uiRestoreMachine},
        {CHROME_PROFILE, &uiChromeFolder},
        {START_STYLE, &uiStartRules},
        {RESET_WINDOWS, &uiResetButton},
    };
    SIZE_T i;
    LRESULT index = SendDlgItemMessageW(w, CATALOG, CB_GETCURSEL, 0, 0);
    SetWindowTextW(w, ui(&uiTitle));
    for (i = 0; i < COUNT(controls); i++) SetDlgItemTextW(w, controls[i].id, ui(controls[i].label));
    SendDlgItemMessageW(w, CATALOG, CB_RESETCONTENT, 0, 0);
    for (i = 0; i < FONT_CATALOG_COUNT; i++)
        SendDlgItemMessageW(w, CATALOG, CB_ADDSTRING, 0, (LPARAM)catalogName(&fontCatalog[i]));
    SendDlgItemMessageW(w, CATALOG, CB_SETCURSEL, index == CB_ERR ? 0 : (WPARAM)index, 0);
    if (downloadThread) {
        SetDlgItemTextW(w, GET_FONT, ui(&uiCancelDownload));
        if (WaitForSingleObject(fontJob.cancel, 0) == WAIT_OBJECT_0) status(w, ui(&uiCancelling));
        else showDownloadProgress(w);
    } else {
        catalogLabel(w, catalogSelection(w));
        status(w, ui(&uiReady));
    }
}

static HICON setWindowIcon(HWND window, WPARAM kind, int widthMetric, int heightMetric) {
    HICON icon = (HICON)LoadImageW(GetModuleHandleW(0), MAKEINTRESOURCEW(APP_ICON), IMAGE_ICON,
                                  GetSystemMetrics(widthMetric), GetSystemMetrics(heightMetric), 0);
    if (icon) SendMessageW(window, WM_SETICON, kind, (LPARAM)icon);
    return icon;
}

static INT_PTR CALLBACK dialog(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    (void)lp;
    switch(msg) {
    case WM_INITDIALOG: {
        smallIcon = setWindowIcon(w, ICON_SMALL, SM_CXSMICON, SM_CYSMICON);
        largeIcon = setWindowIcon(w, ICON_BIG, SM_CXICON, SM_CYICON);
        SendDlgItemMessageW(w, UI_LANGUAGE, CB_ADDSTRING, 0, (LPARAM)L"English");
        SendDlgItemMessageW(w, UI_LANGUAGE, CB_ADDSTRING, 0, (LPARAM)L"한국어");
        SendDlgItemMessageW(w, UI_LANGUAGE, CB_SETCURSEL, koreanUi ? 1 : 0, 0);
        SetDlgItemTextW(w,SAMPLE,L"가나다 · 바람이 분다. 한글과 漢字\r\nAa Bb Qq · Il1 | O0 · 0123456789");
        translateWindow(w);
        refresh(w);
        return TRUE;
    }
    case FONT_PROGRESS:
        if(downloadThread && WaitForSingleObject(fontJob.cancel,0)!=WAIT_OBJECT_0) {
            downloadPercent = (DWORD)wp;
            showDownloadProgress(w);
        }
        return TRUE;
    case FONT_FINISHED: finishDownload(w);return TRUE;
    case WM_FONTCHANGE: refreshFonts(w);return TRUE;
    case WM_COMMAND:
        switch(LOWORD(wp)) {
        case UI_LANGUAGE:
            if (HIWORD(wp) == CBN_SELCHANGE) {
                LRESULT choice = SendDlgItemMessageW(w, UI_LANGUAGE, CB_GETCURSEL, 0, 0);
                if (choice == 0 || choice == 1) {
                    LONG error;
                    koreanUi = choice == 1;
                    error = saveUiLanguage();
                    translateWindow(w);
                    currentSettings(w);
                    if (error) showError(w, ui(&uiLanguageSaveError), error);
                }
            }
            return TRUE;
        case IDCANCEL: closeWindow(w);return TRUE;
        case CATALOG:
            if(HIWORD(wp)==CBN_SELCHANGE) {
                const CatalogFont *f=catalogSelection(w);
                awaitingInstall=0;
                if(f) {
                    catalogLabel(w,f);
                    if(pickCatalog(w,f)) status(w,ui(&uiInstalledSelected));
                    else {
                        SendDlgItemMessageW(w,FAMILY,CB_SETCURSEL,(WPARAM)-1,0);selected[0]=0;
                        status(w,f->url ? ui(&uiMissingDownload) : ui(&uiMissingSystemFont));
                    }
                }
            }
            return TRUE;
        case GET_FONT: startDownload(w);return TRUE;
        case RESET_WINDOWS: resetWindows(w);return TRUE;
        case FAMILY: if(HIWORD(wp)==CBN_SELCHANGE) showSample(w);return TRUE;
        case SYNC_SESSION: status(w,sessionStatus(syncSession()));currentSettings(w);return TRUE;
        case REFRESH: status(w,ui(&uiRefreshed));refreshFonts(w);return TRUE;
        case SANS: case SERIF:
            if(!pick(w,LOWORD(wp)==SANS ? sans : serif)) {
                if(uiMessage(w,ui(&uiOpenBundledFont),L"Noto CJK KR",MB_YESNO|MB_ICONINFORMATION)==IDYES)
                    openFonts(w,LOWORD(wp)==SANS ? L"NotoSansCJKkr-Regular.otf" : L"NotoSerifCJKkr-Regular.otf");
            }
            return TRUE;
        case INSTALL: openFonts(w,0);return TRUE;
        case CHROME_PROFILE: chromeProfile(w);return TRUE;
        case START_STYLE: startStyle(w);return TRUE;
        case APPLY_USER: case RESTORE_USER: case APPLY_PC: case RESTORE_PC:
            doAction(w,LOWORD(wp)==APPLY_PC || LOWORD(wp)==RESTORE_PC,LOWORD(wp)==RESTORE_USER || LOWORD(wp)==RESTORE_PC);
            return TRUE;
        }
        break;
    case WM_CLOSE: closeWindow(w);return TRUE;
    }
    return FALSE;
}
static int run(void) {
    HANDLE token=0;TOKEN_ELEVATION info={0};DWORD size=0;INT_PTR result;
    if(OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token)) {
        if(GetTokenInformation(token,TokenElevation,&info,sizeof(info),&size)) elevated=info.TokenIsElevated!=0;
        CloseHandle(token);
    }
    {
        int argc=0; WCHAR **argv=CommandLineToArgvW(GetCommandLineW(),&argc);
        BOOL machineOnly;
        if(!argv)return ERROR_GEN_FAILURE;
        machineOnly=argc==2 && equal(argv[1],L"--reset-machine-fonts");
        if (!machineOnly) {
            koreanUi = preferredKorean();
            if (argc == 2 && equal(argv[1], L"--ui-en")) koreanUi = FALSE;
            if (argc == 2 && equal(argv[1], L"--ui-ko")) koreanUi = TRUE;
        }
        LocalFree(argv);
        if(machineOnly)return elevated ? (int)resetMachine() : ERROR_ACCESS_DENIED;
    }
    result=DialogBoxParamW(GetModuleHandleW(0),MAKEINTRESOURCEW(MAIN_DIALOG),0,dialog,0);
    if(result==-1) showError(0,ui(&uiOpenDialogError),GetLastError());
    if(previewFont)DeleteObject(previewFont);
    if (smallIcon) DestroyIcon(smallIcon);
    if (largeIcon) DestroyIcon(largeIcon);
    return result==-1 ? 1 : 0;
}
#if defined(PUF_PORTABLE_BUILD)
/* TinyCC's GUI startup. All used Win32 imports are in tools/tinycc/imports. */
int WinMain(HINSTANCE h,HINSTANCE prev,char *args,int show) {
    (void)h;(void)prev;(void)args;(void)show;return run();
}
void _winstart(void) { ExitProcess((UINT)run()); }
#elif defined(PUF_CROSS_ABI)
void startup(void) {ExitProcess((UINT)run());}
#else
int WINAPI wWinMain(HINSTANCE h,HINSTANCE prev,PWSTR cmd,int show) {
    (void)h;(void)prev;(void)cmd;(void)show;return run();
}
#endif
