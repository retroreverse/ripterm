/* Index free space. */

/* Local call target for BCC. The object joiner resolves IxUsed in its own module. */
int far IxUsed() { }

/* Free index space. Calls IxUsed. */
int far IxFreeSpace(char far *index, long page)
{
    return (*(int far *)(*(char far * far *)(index + 4))) - (IxUsed(index,
        page));
}
