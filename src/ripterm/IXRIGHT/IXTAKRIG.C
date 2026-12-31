/* Remove the slot to the right. */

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
extern int far IxEraseSlot();
extern int far CacheWrite();

/* Remove the slot to the right. Uses CacheRead and CacheWrite. */
int far IxTakeRight(Index far *index, long number, int slot)
{
    Page far *page;  /* Result from CacheRead */
    long cache = index->file->cache;  /* Passed to CacheRead */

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
