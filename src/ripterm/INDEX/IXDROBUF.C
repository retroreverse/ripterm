/* Index drop buffers. */

extern long IxCache;  /* Index cache shared across routines */
extern int BufferCount;  /* Buffer count shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxOperation;  /* Index operation shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far CacheShrink();

/* Drop index buffers. Calls CacheShrink. */
int far IxDropBuffers(int index)
{
    IxOperation = 24;
    if (!IxCache) {
        IxError = 3;
        IxErrorSite = 4;
        return 0;
    }
    if ((BufferCount - index) < 4) {
        index = BufferCount;
        index += -4;
    }
    index = CacheShrink(IxCache, index);
    BufferCount -= index;
}
