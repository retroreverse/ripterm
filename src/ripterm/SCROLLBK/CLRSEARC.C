/* Clear search. */

extern char far *WorkBuf;

void far ClearSearch(void)
{
    (*(char far *)(WorkBuf + 30000)) = 0;
}
