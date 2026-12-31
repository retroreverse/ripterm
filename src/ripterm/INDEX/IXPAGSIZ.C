/* Index page size. */

extern int PageSize;
extern int IxOperation;

int far IxPageSize(void)
{
    IxOperation = 22;
    return PageSize;
}
