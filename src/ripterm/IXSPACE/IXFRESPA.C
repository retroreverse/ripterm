/* Index free space. */

int far IxUsed() { }

int far IxFreeSpace(char far *index, long page)
{
    return (*(int far *)(*(char far * far *)(index + 4))) - (IxUsed(index,
        page));
}
