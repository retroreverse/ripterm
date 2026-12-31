/* Cell width. */

extern char FontWidths[];  /* Font widths shared across routines */
extern char FontNumber;  /* Font number shared across routines */

/* Determine the cell width. */
int far CellWidth(void)
{
    return (*(signed char *)&FontWidths[FontNumber << 1]);
}
