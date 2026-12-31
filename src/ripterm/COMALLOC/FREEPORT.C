/* Free port. */

extern int far farfree();

/* Free port. Calls farfree. */
void far FreePort(long block)
{
    farfree(block);
}
