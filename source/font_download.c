/* Only files listed in the versioned catalog can be published to the font cache. */
#if defined(PUF_PORTABLE_BUILD) || defined(PUF_CROSS_ABI)
#include "tests/win_abi.h"
#else
#define _WIN32_WINNT 0x0601
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlobj.h>
#include <wininet.h>
#include <bcrypt.h>
#endif
#include "font_download.h"

const CatalogFont fontCatalog[FONT_CATALOG_COUNT] = {
    {L"Pretendard Regular", L"Pretendard", L"프리텐다드", L"Pretendard-Regular.otf",
     L"https://raw.githubusercontent.com/orioncactus/pretendard/v1.3.9/packages/pretendard/dist/public/static/Pretendard-Regular.otf",
     1574352, "3ffbacde6ab8411f1d2db54bb9b1f0b3ee2a738932033722cf0388c06aed1c93"},
    {L"Spoqa Han Sans Neo Regular (subset)", L"Spoqa Han Sans Neo", L"스포카 한 산스 네오", L"SpoqaHanSansNeo-Regular.ttf",
     L"https://raw.githubusercontent.com/spoqa/spoqa-han-sans/v3.2.1/Subset/SpoqaHanSansNeo/SpoqaHanSansNeo-Regular.ttf",
     883612, "3d1c27799878fe3505c0be480f3ae4bf611bffdb6aeb2cea05e0e379284d3b7c", L"Spoqa Han Sans Neo · 서브셋 Regular"},
    {L"Noto Sans CJK KR Regular", L"Noto Sans CJK KR", 0, L"NotoSansCJKkr-Regular.otf",
     L"https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/Sans/OTF/Korean/NotoSansCJKkr-Regular.otf",
     16433112, "6bcb2a0703aa137e874fc2dffa85f6c21ba9a67fa329e81b8c801663af7e992a"},
    {L"Noto Serif CJK KR Regular", L"Noto Serif CJK KR", 0, L"NotoSerifCJKkr-Regular.otf",
     L"https://raw.githubusercontent.com/notofonts/noto-cjk/Serif2.003/Serif/OTF/Korean/NotoSerifCJKkr-Regular.otf",
     24539640, "77b4b741f864d27f15e90f275b17106dde90b2ad28f82bab72dc95805db5fb42"},
    {L"Malgun Gothic · Windows", L"Malgun Gothic", L"맑은 고딕", 0,0,0,0, L"맑은 고딕 · Windows 제공"},
    {L"Segoe UI · Windows", L"Segoe UI", 0, 0,0,0,0, L"Segoe UI · Windows 제공"},
    {L"Segoe UI Variable · Windows", L"Segoe UI Variable", L"Segoe UI Variable Text", 0,0,0,0, L"Segoe UI Variable · Windows 제공"}
};

/* One worker per process. Keep I/O buffers off the thread's stack. */
static BYTE buffer[65536];
static BOOL stopped(DownloadJob *job) {return WaitForSingleObject(job->cancel,0)==WAIT_OBJECT_0;}

static DWORD verifyFile(const WCHAR *path, DownloadJob *job) {
    static const char digits[]="0123456789abcdef";
    BCRYPT_ALG_HANDLE algorithm=0;
    BCRYPT_HASH_HANDLE hash=0;
    BYTE digest[32];
    DWORD n,i,total=0,error=0;
    HANDLE in=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    if(in==INVALID_HANDLE_VALUE) return GetLastError();
    if(BCryptOpenAlgorithmProvider(&algorithm,L"SHA256",0,0)<0 ||
       BCryptCreateHash(algorithm,&hash,0,0,0,0,0)<0) error=ERROR_GEN_FAILURE;
    while(!error) {
        if(stopped(job)) {error=ERROR_CANCELLED;break;}
        if(!ReadFile(in,buffer,sizeof(buffer),&n,0)) {error=GetLastError();break;}
        if(!n) break;
        if(n>job->font->size-total) {error=ERROR_INVALID_DATA;break;}
        total+=n;
        if(BCryptHashData(hash,buffer,n,0)<0) error=ERROR_GEN_FAILURE;
    }
    if(!error && total!=job->font->size) error=ERROR_INVALID_DATA;
    if(!error && BCryptFinishHash(hash,digest,sizeof(digest),0)<0) error=ERROR_GEN_FAILURE;
    for(i=0;!error && i<sizeof(digest);i++) {
        if(job->font->sha256[2*i]!=digits[digest[i]>>4] ||
           job->font->sha256[2*i+1]!=digits[digest[i]&15]) error=ERROR_INVALID_DATA;
    }
    if(hash) BCryptDestroyHash(hash);
    if(algorithm) BCryptCloseAlgorithmProvider(algorithm,0);
    CloseHandle(in);return error;
}

static DWORD receiveFile(HANDLE out, DownloadJob *job) {
    DWORD n,written,total=0,percent=0,last=101,timeout=15000,error=0;
    DWORD statusSize=sizeof(job->httpStatus);
    HINTERNET request=0, net=InternetOpenW(L"PickUrFont/0.2.6",INTERNET_OPEN_TYPE_PRECONFIG,0,0,0);
    if(!net) return GetLastError();
    InternetSetOptionW(net,INTERNET_OPTION_CONNECT_TIMEOUT,&timeout,sizeof(timeout));
    InternetSetOptionW(net,INTERNET_OPTION_RECEIVE_TIMEOUT,&timeout,sizeof(timeout));
    request=InternetOpenUrlW(net,job->font->url,0,0,INTERNET_FLAG_SECURE|INTERNET_FLAG_RELOAD|
        INTERNET_FLAG_NO_CACHE_WRITE|INTERNET_FLAG_NO_AUTO_REDIRECT|INTERNET_FLAG_NO_UI|
        INTERNET_FLAG_NO_COOKIES,0);
    if(!request) error=GetLastError();
    else if(!HttpQueryInfoW(request,HTTP_QUERY_STATUS_CODE|HTTP_QUERY_FLAG_NUMBER,&job->httpStatus,&statusSize,0))
        error=GetLastError();
    else if(job->httpStatus!=200) error=ERROR_BAD_NET_RESP;
    while(!error) {
        if(stopped(job)) {error=ERROR_CANCELLED;break;}
        if(!InternetReadFile(request,buffer,sizeof(buffer),&n)) {error=GetLastError();break;}
        if(!n) break;
        if(n>job->font->size-total) {error=ERROR_INVALID_DATA;break;}
        if(!WriteFile(out,buffer,n,&written,0)) {error=GetLastError();break;}
        if(written!=n) {error=ERROR_WRITE_FAULT;break;}
        total+=n;percent=(DWORD)((unsigned long long)total*100/job->font->size);
        if(last!=percent) {PostMessageW(job->window,FONT_PROGRESS,percent,0);last=percent;}
    }
    if(!error && total!=job->font->size) error=ERROR_INVALID_DATA;
    if(request) InternetCloseHandle(request);
    InternetCloseHandle(net);
    return error;
}

static BOOL joinPath(WCHAR *out,DWORD capacity,const WCHAR *base,const WCHAR *tail) {
    DWORD i=0,j=0;
    while(base[i] && i+1<capacity) {out[i]=base[i];i++;}
    if(base[i] || i+2>=capacity) return FALSE;
    if(i && out[i-1]!=L'\\') out[i++]=L'\\';
    while(tail[j] && i+1<capacity) out[i++]=tail[j++];
    out[i]=0;return !tail[j];
}
static DWORD cacheFont(DownloadJob *job) {
    WCHAR base[MAX_PATH],dir[MAX_PATH],tmp[MAX_PATH];
    HANDLE out;
    DWORD error;
    if(SHGetFolderPathW(0,CSIDL_LOCAL_APPDATA,0,SHGFP_TYPE_CURRENT,base)<0) return ERROR_PATH_NOT_FOUND;
    if(!joinPath(dir,MAX_PATH,base,L"PickUrFont\\Downloads") ||
       !joinPath(job->path,MAX_PATH,dir,job->font->file)) return ERROR_FILENAME_EXCED_RANGE;
    error=(DWORD)SHCreateDirectoryExW(0,dir,0);
    if(error && error!=ERROR_ALREADY_EXISTS && error!=ERROR_FILE_EXISTS) return error;
    error=verifyFile(job->path,job);
    if(!error || (error!=ERROR_FILE_NOT_FOUND && error!=ERROR_INVALID_DATA)) return error;
    if(!GetTempFileNameW(dir,L"puf",0,tmp)) return GetLastError();
    out=CreateFileW(tmp,GENERIC_WRITE,0,0,TRUNCATE_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
    if(out==INVALID_HANDLE_VALUE) error=GetLastError();
    else {
        error=receiveFile(out,job);
        if(!CloseHandle(out) && !error) error=GetLastError();
        if(!error) error=verifyFile(tmp,job);
        if(!error && stopped(job)) error=ERROR_CANCELLED;
        if(!error) {
            if(MoveFileExW(tmp,job->path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) tmp[0]=0;
            else {
                error=GetLastError();
                /* Another instance can finish the same file while we are downloading. */
                if(!verifyFile(job->path,job)) error=0;
            }
        }
    }
    if(tmp[0]) DeleteFileW(tmp);
    return error;
}
DWORD WINAPI downloadFont(void *parameter) {
    DownloadJob *job=(DownloadJob*)parameter;
    job->error=cacheFont(job);
    PostMessageW(job->window,FONT_FINISHED,0,0);
    return job->error;
}
