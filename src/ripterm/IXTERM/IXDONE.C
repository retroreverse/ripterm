/* Close all index files and shut down the cache. */

extern int IxCache, IxCacheSeg;  /* Used together in DbDone */
extern int IxHandles, IxHandlesSeg;  /* Used together in IxDone */
extern int IxError, IxOperation, IxErrorSite;  /* Used together in IxAddBuffers */
extern int far IxClose();
extern void far IxReset();
extern int far CacheDone();

/* Close all index files and shut down the cache. Uses IxClose and IxReset. */
int far IxDone(void)
{
    int error, site;  /* Local copy of IxError, Local copy of IxErrorSite */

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
