/* Col pixels. */

extern char FontWidths[];
extern char FontNumber;

int far ColPixels(int cols)
{
    return (*(signed char *)&FontWidths[FontNumber << 1]) * cols;
}
