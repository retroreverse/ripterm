/* Index add buffers. */

extern long IxCache;
extern int BufferCount;
extern int IxError;
extern int IxOperation;
extern int IxErrorSite;
extern int far CacheGrow();

int far IxAddBuffers(int index)
{
    int result;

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
