/* Index buffer count. */

extern int BufferCount;
extern int IxOperation;

int far IxBufferCount(void)
{
    IxOperation = 21;
    return BufferCount;
}
