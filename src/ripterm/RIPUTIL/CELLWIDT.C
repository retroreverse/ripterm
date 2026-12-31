/* Cell width. */

extern char FontWidths[];
extern char FontNumber;

int far CellWidth(void)
{
    return (*(signed char *)&FontWidths[FontNumber << 1]);
}
