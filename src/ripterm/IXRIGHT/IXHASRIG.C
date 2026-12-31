/* Check for a slot to the right. */

typedef struct {
    char header[32];  /* Header */
    long cache;  /* Cache */
} IndexFile;

typedef struct {
    long id;  /* Identifier */
    IndexFile far *file;  /* File reference */
} Index;

typedef struct {
    long links[3];  /* Links */
    int count;  /* Element count */
} Page;

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern Page far * far CacheRead();
extern int far CacheRelease();

/* Check for a slot to the right. Calls CacheRead and CacheRelease. */
int far IxHasRight(Index far *index, long number, int slot)
{
    int found;  /* Value returned to the caller */
    Page far *page;  /* Result from CacheRead */
    long cache = index->file->cache;  /* Passed to CacheRead */

    if (!number)
        return 0;
    if (!(page = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 28;
        return -1;
    }
    if (page->count - 1 > slot)
        found = 1;
    else
        found = 0;
    if (CacheRelease(cache, page) == -1) {
        IxError = 9;
        IxErrorSite = 28;
        return -1;
    }
    return found;
}
