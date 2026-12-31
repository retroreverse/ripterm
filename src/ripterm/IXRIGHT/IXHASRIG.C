/* Check for a slot to the right. */

typedef struct {
    char header[32];
    long cache;
} IndexFile;

typedef struct {
    long id;
    IndexFile far *file;
} Index;

typedef struct {
    long links[3];
    int count;
} Page;

extern int IxError, IxErrorSite;
extern Page far * far CacheRead();
extern int far CacheRelease();

int far IxHasRight(Index far *index, long number, int slot)
{
    int found;
    Page far *page;
    long cache = index->file->cache;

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
