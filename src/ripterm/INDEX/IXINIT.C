/* Index init. */

extern long IxCache;
extern int PageSize;
extern int BufferCount;
extern int IxError;
extern int IxOperation;
extern int IxErrorSite;
extern long far CacheInit();

int far IxInit(int index, int page)
{
    IxOperation = 1;
    if (IxCache) {
        IxError = 4;
    resume:;
        IxErrorSite = 4;
        return -1;
    }
    if (!index) {
        index = 5;
    }
    if (!page) {
        page = 512;
    }
    if (index < 4) {
        index = 4;
    }
    if (page < 26) {
        page = 512;
    }
    if (!(IxCache = CacheInit(page, index))) {
        IxError = 5;
        goto resume;
    }
    PageSize = page;
    BufferCount = index;
    return 1;
}
