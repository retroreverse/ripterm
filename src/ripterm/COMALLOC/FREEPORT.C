/* Free port. */

extern int far farfree();

void far FreePort(long block)
{
    farfree(block);
}
