/* Free transfer. */

extern int far farfree();

void far FreeXfer(long block)
{
    farfree(block);
}
