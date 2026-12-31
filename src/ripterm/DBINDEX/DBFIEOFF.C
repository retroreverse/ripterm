/* Database field offset. */

int far DbFieldOffset(char far *db, char far *record, int field, char far
    *length)
{
    long offset;
    char far *cursor;

    offset = (long)(db + field);
    cursor = (*(char far * far *)record);
    while ((*(unsigned int *)(char *)&cursor) < (*(unsigned int *)(char
        *)&offset) && (*(char far *)length) != 0) {
        (*(char far *)cursor) = (*(char far *)length);
        (*(int *)(char *)&length)++;
        (*(int *)(char *)&cursor)++;
    }
    if ((*(unsigned int *)(char *)&cursor) < (*(unsigned int *)(char
        *)&offset)) {
        (*(char far *)cursor) = 0;
        (*(int *)(char *)&cursor)++;
        (*(long far *)record) = (*(long *)&cursor);
        return 1;
    }
    return -1;
}
