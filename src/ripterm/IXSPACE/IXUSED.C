/* Index used. */

/* Handle used in the index tree. Called by IxDeletePage and IxFreeSpace. */
int far IxUsed(char far *index, char far *page)
{
    int value;
    int temp;
    int temp2;

    temp = 16;
    if ((*(long far *)page) == (-1L)) {
        value = (*(int far *)(page + 12));
        value <<= 3;
    } else {
        value = (*(int far *)(page + 12)) * 12;
    }
    temp2 = (*(int far *)(*(char far * far *)(index + 4))) - (*(int far
        *)(page + 14));
    return (temp + value) + temp2;
}
