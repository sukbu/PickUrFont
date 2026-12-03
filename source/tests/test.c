/* Independent in-memory registry double for checking the shipped C implementation. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define PUF_CROSS_ABI 1
#include "../PickUrFont.c"
typedef struct {BOOL present;Value v;} Cell;
typedef struct {Cell value[10];} Key;
static Key preferences;
static WORD testDisplayLanguage = 0x0409;
WORD GetUserDefaultUILanguage(void) { return testDisplayLanguage; }
static Key live[2][2], staging[2][2], original[2][2];static int fails=0;
int lstrcmpiW(const WCHAR *a,const WCHAR*b) {while(*a && *a==*b){a++;b++;}return (int)*a-(int)*b;}
int CompareStringOrdinal(const WCHAR*a,int an,const WCHAR*b,int bn,BOOL ignore){(void)ignore;return an==bn && !memcmp(a,b,an*2) ? CSTR_EQUAL : 1;}
static int item(const WCHAR *s){
 for(unsigned i=0;i<COUNT(metrics);i++)if(equal(s,metrics[i]))return i;
 if(equal(s,aliases[0]))return 0;
 if(equal(s,aliases[1]))return 1;
 return equal(s,L"Active")?8:9;
}
HANDLE CreateTransaction(void*a,void*b,DWORD c,DWORD d,DWORD e,DWORD f,const WCHAR*g){
 (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;memcpy(staging,live,sizeof live);return (HANDLE)1;
}
BOOL CommitTransaction(HANDLE h){assert(h);memcpy(live,staging,sizeof live);return 1;}
BOOL RollbackTransaction(HANDLE h){assert(h);return 1;}
DWORD GetLastError(void){return 5;}
BOOL CloseHandle(HANDLE h){assert(h);return 1;}
LONG RegCloseKey(HKEY k){assert(k);return 0;}
LONG RegOpenKeyTransactedW(HKEY root,const WCHAR*p,DWORD zero,REGSAM access,HKEY*key,HANDLE t,void*e){
 (void)zero;(void)access;(void)e;*key=&(t?staging:live)[root==HKEY_LOCAL_MACHINE][equal(p,backupPath)];return 0;
}
LONG RegOpenKeyExW(HKEY r,const WCHAR*p,DWORD o,REGSAM a,HKEY*k){
 if (equal(p, preferencePath)) { assert(r == HKEY_CURRENT_USER && a == KEY_QUERY_VALUE); *k = &preferences; return 0; }
 return RegOpenKeyTransactedW(r,p,o,a,k,0,0);
}
LONG RegCreateKeyExW(HKEY root,const WCHAR *path,DWORD reserved,WCHAR *className,DWORD options,
                     REGSAM access,void *security,HKEY *key,DWORD *disposition) {
 assert(root == HKEY_CURRENT_USER && equal(path, preferencePath) && access == KEY_SET_VALUE);
 assert(!reserved && !className && !options && !security && !disposition);
 *key = &preferences;
 return 0;
}
LONG RegCreateKeyTransactedW(HKEY r,const WCHAR*p,DWORD o,WCHAR*c,DWORD op,REGSAM a,void*sa,HKEY*k,DWORD*disp,HANDLE t,void*e){
 (void)c;(void)op;(void)sa;(void)disp;return RegOpenKeyTransactedW(r,p,o,a,k,t,e);
}
LONG RegQueryValueExW(HKEY k,const WCHAR*n,DWORD*res,DWORD*t,BYTE*b,DWORD*len){
 (void)res;Cell*c=&((Key*)k)->value[item(n)];if(!c->present)return 2;
 if(*len<c->v.size)return 234;
 *t=c->v.type;*len=c->v.size;memcpy(b,c->v.data.bytes,*len);return 0;
}
LONG RegSetValueExW(HKEY k,const WCHAR*n,DWORD res,DWORD t,const BYTE*b,DWORD len){
 (void)res;if(fails && --fails==0)return 5;
 Cell*c=&((Key*)k)->value[item(n)];c->present=1;c->v.type=t;c->v.size=len;memcpy(c->v.data.bytes,b,len);return 0;
}
LONG RegDeleteValueW(HKEY k,const WCHAR*n){Cell*c=&((Key*)k)->value[item(n)];if(!c->present)return 2;memset(c,0,sizeof(*c));return 0;}
static void testUser(void){
 BOOL ch=0;Key *u=&live[0][0];
 for(unsigned i=0;i<6;i++){
  if(i==2)continue;
  Cell*c=&u->value[i];c->present=1;c->v.type=REG_BINARY;c->v.size=sizeof(LOGFONTW);
  c->v.data.font.lfWeight=400+(int)i;c->v.data.font.lfHeight=-18;setText(c->v.data.font.lfFaceName,32,serif);
 }
 memcpy(original,live,sizeof live);
 assert(!change(0,0,sans,&ch) && ch && hasBackup(0));
 for(unsigned i=0;i<6;i++)if(i!=2){assert(equal(u->value[i].v.data.font.lfFaceName,sans));assert(!memcmp(u->value[i].v.data.bytes,original[0][0].value[i].v.data.bytes,28));}
 assert(!u->value[2].present && !change(0,0,sans,&ch) && !ch);
 assert(!change(0,0,L"Arial",&ch) && ch);
 assert(!change(0,1,0,&ch) && ch && !hasBackup(0));
 assert(!memcmp(u,&original[0][0],sizeof *u));
 /* Write failure halfway through first apply must leave both registry branches intact. */
 memset(&live[0][1],0,sizeof(Key));fails=4;
 assert(change(0,0,sans,&ch)==5 && !ch && !memcmp(live,original,sizeof live));
 u->value[0].v.size=60;assert(change(0,0,sans,&ch)==ERROR_INVALID_DATA && !hasBackup(0));u->value[0].v.size=92;
}
static void testMachine(void){
 BOOL ch=0;Key *m=&live[1][0];Cell *old=&m->value[0];old->present=1;
 old->v.type=REG_SZ;old->v.size=(length(serif)+1)*2;setText(old->v.data.text,512,serif);
 assert(!change(1,0,sans,&ch) && ch && hasBackup(1));
 assert(equal(m->value[0].v.data.text,sans) && equal(m->value[1].v.data.text,sans));
 assert(!change(1,0,L"Segoe UI",&ch) && ch && !m->value[0].present && equal(m->value[1].v.data.text,L"Segoe UI"));
 assert(!change(1,1,0,&ch) && ch && !hasBackup(1));
 assert(m->value[0].present && equal(m->value[0].v.data.text,serif) && !m->value[1].present);
 m->value[9]=*old;assert(change(1,0,sans,&ch)==ERROR_CIRCULAR_DEPENDENCY && !hasBackup(1));
 assert(familyInRegistration(L"Noto Sans CJK KR (OpenType)",sans));
 assert(familyInRegistration(L"Noto Sans CJK JP & Noto Sans CJK KR Regular (OpenType)",sans));
 assert(!familyInRegistration(L"Noto Sans CJK KR Display (OpenType)",sans));
}
static SessionFonts desktop;
static int writes,broadcasts,failIcon,denyRollback;
BOOL SystemParametersInfoW(UINT action,UINT size,void *value,UINT flags) {
 assert(flags==0);
 switch(action) {
 case SPI_GETNONCLIENTMETRICS:
  assert(size==sizeof(desktop.windows) && ((NONCLIENTMETRICSW*)value)->cbSize==size);
  memcpy(value,&desktop.windows,size);return TRUE;
 case SPI_GETICONTITLELOGFONT:
  assert(size==sizeof(desktop.icon));memcpy(value,&desktop.icon,size);return TRUE;
 case SPI_SETNONCLIENTMETRICS:
  assert(size==sizeof(desktop.windows));++writes;
  if(denyRollback && equal(((NONCLIENTMETRICSW*)value)->lfMenuFont.lfFaceName,serif)) return FALSE;
  memcpy(&desktop.windows,value,size);return TRUE;
 case SPI_SETICONTITLELOGFONT:
  assert(size==sizeof(desktop.icon));++writes;if(failIcon)return FALSE;
  memcpy(&desktop.icon,value,size);return TRUE;
 }
 assert(0);return FALSE;
}
LRESULT SendMessageTimeoutW(HWND hwnd,UINT m,WPARAM action,LPARAM data,UINT flags,UINT ms,uintptr_t *result) {
 assert(hwnd==HWND_BROADCAST && m==WM_SETTINGCHANGE && !data && flags==SMTO_ABORTIFHUNG && ms && !result);
 assert(action==SPI_SETNONCLIENTMETRICS || action==SPI_SETICONTITLELOGFONT);++broadcasts;return 1;
}
static void testSession(void){
 unsigned i;Key* account=&live[0][0];SessionFonts previous;
 memset(account,0,sizeof(*account));desktop.windows.cbSize=sizeof(desktop.windows);
 assert(syncSession()==SESSION_MISSING);
 desktop.windows.iScrollWidth=21;
 for(i=0;i<6;i++){
  Cell *v=&account->value[i];LOGFONTW *f=sessionFace(&desktop,i);
  v->present=1;v->v.type=REG_BINARY;v->v.size=sizeof(LOGFONTW);
  setText(v->v.data.font.lfFaceName,32,sans);
  f->lfWeight=400+(int)i;f->lfHeight=-19;setText(f->lfFaceName,32,serif);
 }
 previous=desktop;
 assert(syncSession()==SESSION_CHANGED && writes==2 && broadcasts==2);
 assert(desktop.windows.iScrollWidth==21);
 for(i=0;i<6;i++){LOGFONTW *f=sessionFace(&desktop,i);assert(equal(f->lfFaceName,sans) && f->lfWeight==400+(int)i && f->lfHeight==-19);}
 assert(syncSession()==SESSION_MATCH && writes==2);
 desktop=previous;failIcon=1;
 assert(syncSession()==SESSION_ERROR && matches(&desktop,&previous) && broadcasts==2);
 denyRollback=1;assert(syncSession()==SESSION_PARTIAL && equal(desktop.windows.lfMenuFont.lfFaceName,sans));
 denyRollback=0;failIcon=0;
 assert(syncSession()==SESSION_CHANGED && broadcasts==3);
 account->value[5].present=0;setText(desktop.icon.lfFaceName,32,L"Third-party");
 assert(syncSession()==SESSION_MATCH && equal(desktop.icon.lfFaceName,L"Third-party"));
}

static void testDefaults(void) {
    LOGFONTW defaults[6]={{0}};BOOL ch,present;
    Key userBefore,pcBefore,baseline;unsigned i;
    memset(live,0,sizeof(live));
    for(i=0;i<6;i++) {
        const WCHAR *name=(i==5 ? L"Windows icon" : L"Windows menu");
        defaults[i].lfHeight=-17;defaults[i].lfWeight=400;
        setText(defaults[i].lfFaceName,32,name);
        if(i!=3) {
            Cell *c=&live[0][0].value[i];c->present=1;c->v.type=REG_BINARY;c->v.size=sizeof(LOGFONTW);
            c->v.data.font.lfHeight=-22;c->v.data.font.lfWeight=640;setText(c->v.data.font.lfFaceName,32,serif);
        }
    }
    userBefore=live[0][0];
    assert(!change(0,0,sans,&ch) && ch);
    baseline=live[0][1];
    assert(!changeValues(0,RESET_FONT,0,defaults,&ch) && ch);
    assert(!memcmp(&baseline,&live[0][1],sizeof baseline));
    for(i=0;i<6;i++){
        LOGFONTW *lf=&live[0][0].value[i].v.data.font;
        assert(equal(lf->lfFaceName,defaults[i].lfFaceName));
        assert(lf->lfHeight==(i==3 ? -17 : -22) && lf->lfWeight==(i==3 ? 400 : 640));
    }
    assert(!changeValues(0,RESET_FONT,0,defaults,&ch) && !ch);
    assert(!change(0,1,0,&ch) && ch && !memcmp(&live[0][0],&userBefore,sizeof userBefore));
    /* Without a previous backup the reset itself captures the pre-reset state. */
    assert(!changeValues(0,RESET_FONT,0,defaults,&ch) && hasBackup(0));
    assert(!change(0,1,0,&ch) && !memcmp(&live[0][0],&userBefore,sizeof userBefore));
    fails=4;assert(changeValues(0,RESET_FONT,0,defaults,&ch)==5);
    assert(!memcmp(&live[0][0],&userBefore,sizeof userBefore) && !hasBackup(0));
    assert(!machineRules(&present) && !present && !resetMachine());
    for(i=0;i<2;i++) {
        Cell *c=&live[1][0].value[i];c->present=1;c->v.type=REG_SZ;c->v.size=(length(sans)+1)*2;
        setText(c->v.data.text,512,sans);
    }
    live[1][0].value[9]=live[1][0].value[1];pcBefore=live[1][0];
    assert(!machineRules(&present) && present);
    assert(!resetMachine() && !machineRules(&present) && !present && hasBackup(1));
    assert(live[1][0].value[9].present && !resetMachine());
    assert(!change(1,1,0,&ch) && !memcmp(&live[1][0],&pcBefore,sizeof pcBefore));
}
static void testUiLanguage(void) {
    const CatalogFont font = {.label = L"Malgun Gothic", .koreanLabel = L"맑은 고딕"};
    Cell *saved = &preferences.value[item(L"KoreanUI")];
    Key fontSettingsBefore[2][2];
    memcpy(fontSettingsBefore, live, sizeof(live));
    testDisplayLanguage = 0x0412;
    assert(preferredKorean());
    testDisplayLanguage = 0x0407;
    assert(!preferredKorean() && !saved->present);
    koreanUi = TRUE;
    assert(!saveUiLanguage() && preferredKorean());
    assert(uiLanguageId() == 0x0412 && equal(ui(&uiResetTitle), L"Windows 기본 글꼴로 초기화"));
    assert(equal(catalogName(&font), font.koreanLabel));
    testDisplayLanguage = 0x0412;
    koreanUi = FALSE;
    assert(!saveUiLanguage() && !preferredKorean());
    assert(uiLanguageId() == 0x0409 && equal(ui(&uiResetTitle), L"Reset to Windows default fonts"));
    assert(equal(catalogName(&font), font.label));
    koreanUi = TRUE;
    fails = 1;
    assert(saveUiLanguage() != 0 && !preferredKorean());
    saved->v.type = REG_SZ;
    assert(preferredKorean());
    saved->v.type = REG_DWORD;
    saved->v.size = 2;
    assert(preferredKorean());
    saved->v.size = sizeof(DWORD);
    memset(saved->v.data.bytes, 0xff, sizeof(DWORD));
    assert(preferredKorean());
    assert(!memcmp(live, fontSettingsBefore, sizeof(live)));
    puts("PASS: language defaults, persistence, write failure, invalid preferences and isolated font settings.");
}
int main(void){testUiLanguage();testUser();testMachine();testSession();testDefaults();puts("PASS: per-user and machine switches, first baseline, repeated apply, exact restore, absent entries, cycle protection, transaction failure, malformed input font registration, stale session refresh, retry, rollback partial failure, Windows default reset, independent alias removal, idempotence, preserved baseline and reset rollback.");}
