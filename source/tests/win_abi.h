#include <stddef.h>
#ifndef __TINYC__
#include <stdint.h>
#endif
typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef wchar_t WCHAR;
typedef uint32_t DWORD, UINT, REGSAM;
typedef int32_t LONG,BOOL;
typedef size_t SIZE_T,WPARAM;
typedef intptr_t LPARAM,INT_PTR,LRESULT;
typedef void *HANDLE,*HKEY,*HWND,*HFONT,*HDC,*HINSTANCE,*HGDIOBJ,*HICON;
typedef struct {LONG lfHeight,lfWidth,lfEscapement,lfOrientation,lfWeight;BYTE lfItalic,lfUnderline,lfStrikeOut,lfCharSet,lfOutPrecision,lfClipPrecision,lfQuality,lfPitchAndFamily; WCHAR lfFaceName[32];} LOGFONTW;
typedef struct {DWORD TokenIsElevated;} TOKEN_ELEVATION;
typedef struct textmetric TEXTMETRICW;
typedef int (*FONTENUMPROCW)(const LOGFONTW*,const TEXTMETRICW*,DWORD,LPARAM);
typedef INT_PTR (*DLGPROC)(HWND,UINT,WPARAM,LPARAM);
typedef char check_logfont_layout[sizeof(LOGFONTW)==92 && offsetof(LOGFONTW,lfFaceName)==28 ? 1 : -1];
#define CALLBACK
#define ERROR_FILE_NOT_FOUND 2
#define ERROR_PATH_NOT_FOUND 3
#define ERROR_INVALID_DATA 13
#define ERROR_WRITE_FAULT 29
#define ERROR_MORE_DATA 234
#define ERROR_NO_MORE_ITEMS 259
#define ERROR_CIRCULAR_DEPENDENCY 1059
#define MB_OK 0
#define MB_OKCANCEL 1
#define MB_YESNO 4
#define MB_ICONERROR 16
#define MB_ICONQUESTION 32
#define MB_ICONINFORMATION 64
#define MB_DEFBUTTON2 256
#define IDOK 1
#define IDCANCEL 2
#define IDYES 6
#define SW_SHOWNORMAL 1
#define TRUE 1
#define FALSE 0
#define HKEY_CURRENT_USER ((HKEY)(intptr_t)(int32_t)0x80000001)
#define HKEY_LOCAL_MACHINE ((HKEY)(intptr_t)(int32_t)0x80000002)
#define KEY_WOW64_64KEY 256
#define KEY_SET_VALUE 2
#define KEY_QUERY_VALUE 1
#define REG_OPTION_NON_VOLATILE 0
#define REG_NONE 0
#define REG_SZ 1
#define REG_BINARY 3
#define REG_DWORD 4
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#define FORMAT_MESSAGE_FROM_SYSTEM 4096
#define FORMAT_MESSAGE_IGNORE_INSERTS 512
#define INVALID_FILE_ATTRIBUTES 0xffffffffu
#define FILE_ATTRIBUTE_DIRECTORY 16
#define DEFAULT_CHARSET 1
#define SYMBOL_CHARSET 2
#define LOGPIXELSY 90
#define WM_SETREDRAW 11
#define WM_SETFONT 48
#define WM_CLOSE 16
#define IMAGE_ICON 1
#define ICON_SMALL 0
#define ICON_BIG 1
#define WM_SETICON 0x0080
#define SM_CXICON 11
#define SM_CYICON 12
#define SM_CXSMICON 49
#define SM_CYSMICON 50
#define WM_INITDIALOG 272
#define WM_COMMAND 273
#define CB_ERR (-1)
#define CB_ADDSTRING 0x143
#define CB_FINDSTRINGEXACT 0x158
#define CB_RESETCONTENT 0x14b
#define CB_SETCURSEL 0x14e
#define CBN_SELCHANGE 1
#define CSTR_EQUAL 2
#define TOKEN_QUERY 8
#define TokenElevation 20
#define LOWORD(w) ((WORD)(w))
#define HIWORD(w) ((WORD)((w)>>16))
#define MAKEINTRESOURCEW(i) ((const WCHAR*)(uintptr_t)(WORD)(i))
extern HANDLE CreateTransaction(void*,void*,DWORD,DWORD,DWORD,DWORD,const WCHAR*);
extern BOOL CommitTransaction(HANDLE),RollbackTransaction(HANDLE),CloseHandle(HANDLE);
extern LONG RegOpenKeyExW(HKEY,const WCHAR*,DWORD,REGSAM,HKEY*);
extern LONG RegOpenKeyTransactedW(HKEY,const WCHAR*,DWORD,REGSAM,HKEY*,HANDLE,void*);
extern LONG RegCreateKeyTransactedW(HKEY,const WCHAR*,DWORD,WCHAR*,DWORD,REGSAM,void*,HKEY*,DWORD*,HANDLE,void*);
extern LONG RegQueryValueExW(HKEY,const WCHAR*,DWORD*,DWORD*,BYTE*,DWORD*);
extern LONG RegSetValueExW(HKEY,const WCHAR*,DWORD,DWORD,const BYTE*,DWORD);
extern LONG RegDeleteValueW(HKEY,const WCHAR*),RegCloseKey(HKEY);
extern LONG RegEnumValueW(HKEY,DWORD,WCHAR*,DWORD*,DWORD*,DWORD*,BYTE*,DWORD*);
extern BOOL OpenProcessToken(HANDLE,DWORD,HANDLE*),GetTokenInformation(HANDLE,int,void*,DWORD,DWORD*);
extern int lstrcmpiW(const WCHAR*,const WCHAR*),CompareStringOrdinal(const WCHAR*,int,const WCHAR*,int,BOOL),MulDiv(int,int,int);
extern DWORD GetLastError(void),GetModuleFileNameW(HINSTANCE,WCHAR*,DWORD),GetWindowsDirectoryW(WCHAR*,UINT),GetFileAttributesW(const WCHAR*);
extern DWORD FormatMessageW(DWORD,const void*,DWORD,DWORD,WCHAR*,DWORD,void*);
extern HANDLE GetCurrentProcess(void);
extern HINSTANCE GetModuleHandleW(const WCHAR*);
extern void ExitProcess(UINT) __attribute__((noreturn));
extern HANDLE LoadImageW(HINSTANCE,const WCHAR*,UINT,int,int,UINT);
extern int GetSystemMetrics(int);
extern BOOL DestroyIcon(HICON);
extern HWND GetDlgItem(HWND,int);
extern BOOL SetDlgItemTextW(HWND,int,const WCHAR*),EnableWindow(HWND,BOOL),EndDialog(HWND,INT_PTR),InvalidateRect(HWND,const void*,BOOL);
extern UINT GetDlgItemTextW(HWND,int,WCHAR*,int);
extern int MessageBoxW(HWND,const WCHAR*,const WCHAR*,UINT),ReleaseDC(HWND,HDC);
extern INT_PTR DialogBoxParamW(HINSTANCE,const WCHAR*,HWND,DLGPROC,LPARAM);
extern LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM),SendDlgItemMessageW(HWND,int,UINT,WPARAM,LPARAM);
extern HDC GetDC(HWND);
extern int GetDeviceCaps(HDC,int),EnumFontFamiliesExW(HDC,LOGFONTW*,FONTENUMPROCW,LPARAM,DWORD);
extern HFONT CreateFontIndirectW(const LOGFONTW*);
extern BOOL DeleteObject(HGDIOBJ);
extern HINSTANCE ShellExecuteW(HWND,const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*,int);
#define CB_GETCURSEL 0x147
#define CB_GETLBTEXT 0x148
#define CB_GETLBTEXTLEN 0x149

/* Win32 non-client metrics for Windows Vista and later. */
typedef struct {
    UINT cbSize;
    int iBorderWidth, iScrollWidth, iScrollHeight, iCaptionWidth, iCaptionHeight;
    LOGFONTW lfCaptionFont;
    int iSmCaptionWidth, iSmCaptionHeight;
    LOGFONTW lfSmCaptionFont;
    int iMenuWidth, iMenuHeight;
    LOGFONTW lfMenuFont, lfStatusFont, lfMessageFont;
    int iPaddedBorderWidth;
} NONCLIENTMETRICSW;
typedef char check_nonclient_layout[sizeof(NONCLIENTMETRICSW)==504 ? 1 : -1];
#define SPI_GETNONCLIENTMETRICS 0x0029
#define SPI_SETNONCLIENTMETRICS 0x002a
#define SPI_GETICONTITLELOGFONT 0x001f
#define SPI_SETICONTITLELOGFONT 0x0022
#define HWND_BROADCAST ((HWND)(uintptr_t)0xffff)
#define WM_SETTINGCHANGE 0x001a
#define SMTO_ABORTIFHUNG 2
extern BOOL SystemParametersInfoW(UINT,UINT,void*,UINT);
extern LRESULT SendMessageTimeoutW(HWND,UINT,WPARAM,LPARAM,UINT,UINT,uintptr_t*);
extern HGDIOBJ SelectObject(HDC,HGDIOBJ);
extern int GetTextFaceW(HDC,int,WCHAR*);

/* Download catalog, visual-style defaults, and elevated machine-only reset. */
#define WINAPI
#define MAX_PATH 260
#define WAIT_OBJECT_0 0
#define INFINITE 0xffffffffu
#define ERROR_CANCELLED 1223
#define ERROR_GEN_FAILURE 31
#define ERROR_BAD_NET_RESP 58
#define ERROR_ALREADY_EXISTS 183
#define ERROR_FILE_EXISTS 80
#define ERROR_FILENAME_EXCED_RANGE 206
#define ERROR_ACCESS_DENIED 5
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
#define FILE_SHARE_READ 1
#define FILE_SHARE_DELETE 4
#define OPEN_EXISTING 3
#define TRUNCATE_EXISTING 5
#define FILE_ATTRIBUTE_NORMAL 0x80
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_WRITE_THROUGH 8
#define CSIDL_LOCAL_APPDATA 0x1c
#define SHGFP_TYPE_CURRENT 0
#define INTERNET_OPEN_TYPE_PRECONFIG 0
#define INTERNET_OPTION_CONNECT_TIMEOUT 2
#define INTERNET_OPTION_RECEIVE_TIMEOUT 6
#define INTERNET_FLAG_SECURE 0x00800000u
#define INTERNET_FLAG_RELOAD 0x80000000u
#define INTERNET_FLAG_NO_CACHE_WRITE 0x04000000u
#define INTERNET_FLAG_NO_AUTO_REDIRECT 0x00200000u
#define INTERNET_FLAG_NO_UI 0x00000200u
#define INTERNET_FLAG_NO_COOKIES 0x00080000u
#define HTTP_QUERY_STATUS_CODE 19
#define HTTP_QUERY_FLAG_NUMBER 0x20000000u
#define WM_FONTCHANGE 0x001d
#define TMT_CAPTIONFONT 801
#define TMT_SMALLCAPTIONFONT 802
#define TMT_MENUFONT 803
#define TMT_STATUSFONT 804
#define TMT_MSGBOXFONT 805
#define TMT_ICONTITLEFONT 806
#define SEE_MASK_NOCLOSEPROCESS 0x40
typedef void *BCRYPT_ALG_HANDLE,*BCRYPT_HASH_HANDLE,*HINTERNET,*HTHEME;
typedef struct {
    DWORD cbSize,fMask; HWND hwnd; const WCHAR *lpVerb,*lpFile,*lpParameters,*lpDirectory;
    int nShow; HANDLE hInstApp; void *lpIDList; const WCHAR *lpClass; HKEY hkeyClass;
    DWORD dwHotKey; HANDLE hIcon,hProcess;
} SHELLEXECUTEINFOW;
typedef char check_shell_exec_size[sizeof(SHELLEXECUTEINFOW)==112 ? 1 : -1];
extern LONG SHGetFolderPathW(HWND,int,HANDLE,DWORD,WCHAR*);
extern int SHCreateDirectoryExW(HWND,const WCHAR*,void*);
extern UINT GetTempFileNameW(const WCHAR*,const WCHAR*,UINT,WCHAR*);
extern HANDLE CreateFileW(const WCHAR*,DWORD,DWORD,void*,DWORD,DWORD,HANDLE);
extern BOOL ReadFile(HANDLE,void*,DWORD,DWORD*,void*),WriteFile(HANDLE,const void*,DWORD,DWORD*,void*);
extern BOOL MoveFileExW(const WCHAR*,const WCHAR*,DWORD),DeleteFileW(const WCHAR*);
extern HANDLE CreateThread(void*,SIZE_T,DWORD(*)(void*),void*,DWORD,DWORD*);
extern HANDLE CreateEventW(void*,BOOL,BOOL,const WCHAR*);
extern BOOL SetEvent(HANDLE),PostMessageW(HWND,UINT,WPARAM,LPARAM),GetExitCodeProcess(HANDLE,DWORD*);
extern DWORD WaitForSingleObject(HANDLE,DWORD);
extern HINTERNET InternetOpenW(const WCHAR*,DWORD,const WCHAR*,const WCHAR*,DWORD);
extern BOOL InternetSetOptionW(HINTERNET,DWORD,void*,DWORD);
extern HINTERNET InternetOpenUrlW(HINTERNET,const WCHAR*,const WCHAR*,DWORD,DWORD,uintptr_t);
extern BOOL HttpQueryInfoW(HINTERNET,DWORD,void*,DWORD*,DWORD*),InternetReadFile(HINTERNET,void*,DWORD,DWORD*),InternetCloseHandle(HINTERNET);
extern LONG BCryptOpenAlgorithmProvider(BCRYPT_ALG_HANDLE*,const WCHAR*,const WCHAR*,DWORD);
extern LONG BCryptCreateHash(BCRYPT_ALG_HANDLE,BCRYPT_HASH_HANDLE*,BYTE*,DWORD,BYTE*,DWORD,DWORD);
extern LONG BCryptHashData(BCRYPT_HASH_HANDLE,BYTE*,DWORD,DWORD),BCryptFinishHash(BCRYPT_HASH_HANDLE,BYTE*,DWORD,DWORD);
extern LONG BCryptDestroyHash(BCRYPT_HASH_HANDLE),BCryptCloseAlgorithmProvider(BCRYPT_ALG_HANDLE,DWORD);
extern HTHEME OpenThemeData(HWND,const WCHAR*);
extern LONG GetThemeSysFont(HTHEME,int,LOGFONTW*),CloseThemeData(HTHEME);
extern BOOL ShellExecuteExW(SHELLEXECUTEINFOW*);
extern WCHAR* GetCommandLineW(void);
extern WCHAR** CommandLineToArgvW(const WCHAR*,int*);
extern HANDLE LocalFree(HANDLE);
extern UINT GetSystemDirectoryW(WCHAR*,UINT);
extern WORD GetUserDefaultUILanguage(void);

extern LONG RegCreateKeyExW(HKEY,const WCHAR*,DWORD,WCHAR*,DWORD,REGSAM,void*,HKEY*,DWORD*);
extern BOOL SetWindowTextW(HWND,const WCHAR*);
extern int MessageBoxExW(HWND,const WCHAR*,const WCHAR*,UINT,WORD);
