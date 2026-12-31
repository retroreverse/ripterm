/* Index reset. */

extern int PageSize;  /* Page size shared across routines */
extern int BufferCount;  /* Buffer count shared across routines */

/* Reset index. Called by IxDone. */
void far IxReset(void)
{
    PageSize = 0;
    BufferCount = 0;
}
