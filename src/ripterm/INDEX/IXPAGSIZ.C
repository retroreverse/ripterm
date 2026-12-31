/* Index page size. */

extern int PageSize;  /* Page size shared across routines */
extern int IxOperation;  /* Index operation shared across routines */

/* Index operation for page size. Return PageSize. */
int far IxPageSize(void)
{
    IxOperation = 22;
    return PageSize;
}
