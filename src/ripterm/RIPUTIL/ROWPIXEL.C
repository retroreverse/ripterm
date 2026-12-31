/* Row pixels. */

extern char FontHeights[];
extern char FontNumber;

int far RowPixels(int rows)
{
    return (*(signed char *)&FontHeights[FontNumber << 1]) * rows;
}
