/* Index init. */

extern long IxCache;  /* Index cache shared across routines */
extern int PageSize;  /* Page size shared across routines */
extern int BufferCount;  /* Buffer count shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxOperation;  /* Index operation shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern long far CacheInit();

/* Initialize index. Calls CacheInit. */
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
