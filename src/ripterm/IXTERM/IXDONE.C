/* Close all index files and shut down the cache. */

extern int IxCache, IxCacheSeg;
extern int IxHandles, IxHandlesSeg;
extern int IxError, IxOperation, IxErrorSite;
extern int far IxClose();
extern void far IxReset();
extern int far CacheDone();

int far IxDone(void)
{
    int error, site;

    IxOperation = 2;
    IxError = error = 0;
    IxErrorSite = site = 0;
    if (!(IxCache | IxCacheSeg)) {
        IxError = 3;
        IxErrorSite = 3;
        return -1;
    }
    while (IxHandles | IxHandlesSeg) {
        if (IxClose(IxHandles, IxHandlesSeg) == -1 && !error) {
            error = IxError;
            site = IxErrorSite;
        }
    }
    if (CacheDone(IxCache, IxCacheSeg) == -1 && !error) {
        error = 4;
        site = 5;
    }
    IxCacheSeg = 0;
    IxCache = 0;
    IxReset();
    if (!(IxError = error))
        return 1;
    IxErrorSite = site;
    return -1;
}
