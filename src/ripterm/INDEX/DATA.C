/* Index buffer settings. */

int IxOperation;  /* Used by IxAddBuffers and IxBufferCount */
int IxError;                                /* last index error */
int IxCache = 0;  /* Used by DbDone and IxAddBuffers */
int IxCacheSeg = 0;  /* Shared by DbDone and IxDone */
int PageSize = 0;  /* Used by IxInit and IxPageSize */
int BufferCount = 0;  /* Used by IxAddBuffers and IxBufferCount */
