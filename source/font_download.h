/* Windows types are supplied by the SDK or the portable x64 build header. */
typedef struct {
    const WCHAR *label, *family, *localFamily, *file, *url;
    DWORD size;
    const char *sha256;
    const WCHAR *koreanLabel;
} CatalogFont;

#define FONT_CATALOG_COUNT 7
#define FONT_PROGRESS (0x8000 + 42)
#define FONT_FINISHED (0x8000 + 43)
extern const CatalogFont fontCatalog[FONT_CATALOG_COUNT];

typedef struct {
    const CatalogFont *font;
    HWND window;
    HANDLE cancel;
    WCHAR path[260];
    DWORD error, httpStatus;
} DownloadJob;
DWORD WINAPI downloadFont(void *parameter);
