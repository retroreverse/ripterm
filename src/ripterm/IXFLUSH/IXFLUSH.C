/* Flush the index and retain the first error. */

typedef struct {
    int size;  /* Storage size */
    long root, count, first, last;  /* Root, Element count, First, Last */
    char spare[4];  /* Spare */
    int depth;  /* Depth */
    char reserved[8];  /* Reserved */
    void *cache;  /* Cache */
} IndexFile;

typedef struct {
    void *next;  /* Link to the next entry */
    IndexFile *file;  /* File reference */
    long record;  /* Record reference */
    int status;  /* Operation status */
    long page;  /* Page */
    int slot;  /* Slot number */
} Index;

extern int IxOperation, IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern int IxValid(Index *);
extern int IxValidFile(IndexFile *);
extern int CacheFlush(void *);
extern int IxWriteHeader(IndexFile *);

/* Flush the index and retain the first error. Uses IxValid and IxWriteHeader. */
int IxFlush(Index *index)
{
    IndexFile *file;  /* Passed to IxValidFile */
    void *cache;  /* Passed to CacheFlush */
    int error, site;  /* Local copy of IxError, Local copy of IxErrorSite */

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
