/* Index add buffers. */

extern long IxCache;  /* Index cache shared across routines */
extern int BufferCount;  /* Buffer count shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int IxOperation;  /* Index operation shared across routines */
extern int IxErrorSite;  /* Index error site shared across routines */
extern int far CacheGrow();

/* Add index buffers. Calls CacheGrow. */
int far IxAddBuffers(int index)
{
    int result;  /* Result from CacheGrow */

    IxOperation = 23;
    if (!IxCache) {
        IxError = 3;
        IxErrorSite = 4;
        return 0;
    }
    if ((result = CacheGrow(IxCache, index)) != index) {
        IxError = 5;
        IxErrorSite = 4;
    }
    BufferCount += result;
    return result;
}
