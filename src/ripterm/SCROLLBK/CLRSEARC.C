/* Clear search. */

extern char far *WorkBuf;  /* Working buffer used by AboutPanel */

/* Clear search. Called by ViewHistory. */
void far ClearSearch(void)
{
    (*(char far *)(WorkBuf + 30000)) = 0;
}
