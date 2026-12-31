/* Set up the first page of a new index file. */

typedef struct {
    int size;  /* Storage size */
    long root, first, last, freePage, records;  /* Root, First, Last, Free page, Records */
    int levels, sum;  /* Levels, Sum */
    char links[6];  /* Links */
    long cache;  /* Cache */
} Header;

extern int IxError, IxErrorSite;  /* Used together in IxAddBuffers */
extern int far IxHeaderSum();
extern Header far *CacheNew();
extern int far CacheWrite();

/* Set up the first page of a new index file. Uses IxHeaderSum and CacheWrite. */
int far IxInitHeader(Header far *file, int size)
{
    Header far *page;  /* Result from CacheNew */

    file->size = size;
    file->root = file->first = file->last = file->freePage = file->records =
        file->levels = 0;
    file->sum = IxHeaderSum(file, 12);
    if (!(page = CacheNew(file->cache, 0L))) {
        IxError = 7;
    failed:
        IxErrorSite = 9;
        return -1;
    }
    page->size = file->size;
    page->root = file->root;
    page->first = file->first;
    page->last = file->last;
    page->freePage = file->freePage;
    page->records = file->records;
    page->levels = file->levels;
    page->sum = file->sum;
    if (CacheWrite(file->cache, page, 1) == -1) {
        IxError = 8;
        goto failed;
    }
    return 1;
}
