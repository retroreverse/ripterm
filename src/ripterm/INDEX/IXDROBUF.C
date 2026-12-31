/* Index drop buffers. */

extern long IxCache;
extern int BufferCount;
extern int IxError;
extern int IxOperation;
extern int IxErrorSite;
extern int far CacheShrink();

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
