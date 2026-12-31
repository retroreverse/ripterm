/* Cell height. */

extern char FontHeights[];
extern char FontNumber;

int far CellHeight(void)
{
    return (*(signed char *)&FontHeights[FontNumber << 1]);
}
