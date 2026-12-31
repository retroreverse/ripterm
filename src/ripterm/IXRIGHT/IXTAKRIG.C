/* Remove the slot to the right. */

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
extern int far IxEraseSlot();
extern int far CacheWrite();

int far IxTakeRight(Index far *index, long number, int slot)
{
    Page far *page;
    long cache = index->file->cache;

    if (!(page = CacheRead(cache, number))) {
        IxError = 6;
        IxErrorSite = 28;
        return -1;
    }
    IxEraseSlot(page, slot + 1);
    if (CacheWrite(cache, page, 0) == -1) {
        IxError = 8;
        IxErrorSite = 28;
        return -1;
    }
    return 1;
}
