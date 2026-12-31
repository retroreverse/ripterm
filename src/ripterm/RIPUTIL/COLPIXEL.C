/* Col pixels. */

extern char FontWidths[];  /* Font widths shared across routines */
extern char FontNumber;  /* Font number shared across routines */

/* Determine the column pixels. */
int far ColPixels(int cols)
{
    return (*(signed char *)&FontWidths[FontNumber << 1]) * cols;
}
