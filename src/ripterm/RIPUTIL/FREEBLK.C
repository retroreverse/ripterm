/* Clear the far pointer after releasing the block. */

extern int far farfree();

void far FreeBlock(char far *block)
{
    if ((*(long far *)block)) {
        farfree((*(long far *)block));
    }
    (*(long far *)block) = 0L;
}
