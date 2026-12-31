/* Index buffer count. */

extern int BufferCount;  /* Buffer count shared across routines */
extern int IxOperation;  /* Index operation shared across routines */

/* Index operation for buffer count. Return BufferCount. */
int far IxBufferCount(void)
{
    IxOperation = 21;
    return BufferCount;
}
