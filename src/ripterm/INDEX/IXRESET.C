/* Index reset. */

extern int PageSize;
extern int BufferCount;

void far IxReset(void)
{
    PageSize = 0;
    BufferCount = 0;
}
