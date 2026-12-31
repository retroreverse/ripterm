/* Free transfer. */

extern int far farfree();

/* Free transfer. Calls farfree. */
void far FreeXfer(long block)
{
    farfree(block);
}
