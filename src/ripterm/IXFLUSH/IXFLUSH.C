/* Flush the index and retain the first error. */

typedef struct {
    int size;
    long root, count, first, last;
    char spare[4];
    int depth;
    char reserved[8];
    void *cache;
} IndexFile;

typedef struct {
    void *next;
    IndexFile *file;
    long record;
    int status;
    long page;
    int slot;
} Index;

extern int IxOperation, IxError, IxErrorSite;
extern int IxValid(Index *);
extern int IxValidFile(IndexFile *);
extern int CacheFlush(void *);
extern int IxWriteHeader(IndexFile *);

int IxFlush(Index *index)
{
    IndexFile *file;
    void *cache;
    int error, site;

    IxOperation = 5;
    IxError = error = 0;
    IxErrorSite = site = 0;
    file = index->file;
    cache = file->cache;
    if (IxValid(index) && IxValidFile(file)) {
        if (CacheFlush(cache) == -1) {
            error = 10;
            site = 49;
        }
        if (IxWriteHeader(file) == -1 && !error) {
            error = IxError;
            site = IxErrorSite;
        }
        if (!(IxError = error))
            return 1;
        IxErrorSite = site;
    }
    return -1;
}
