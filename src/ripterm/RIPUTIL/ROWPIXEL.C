/* Row pixels. */

extern char FontHeights[];  /* Font heights shared across routines */
extern char FontNumber;  /* Font number shared across routines */

/* Determine the row pixels. */
int far RowPixels(int rows)
{
    return (*(signed char *)&FontHeights[FontNumber << 1]) * rows;
}
