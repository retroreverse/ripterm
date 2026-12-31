/* Expand one run length encoded scan line. */

extern int PcxStride;
extern int far fgetc();
extern int far memset();

int far PcxRow(char far *row, long stream)
{
    int col, pixel, run;

    col = 0;
    memset(row, 0, PcxStride);
    do {
        if (((pixel = (fgetc(stream)) & 255) & 192) == 192) {
            run = pixel;
            run &= 63;
            pixel = fgetc(stream);
            while (run--) {
                (*(char far *)(row + col)) = (char)pixel;
                col++;
            }
        } else {
            (*(char far *)(row + col)) = (char)pixel;
            col++;
        }
    } while (((unsigned)col) < (*(unsigned int *)&PcxStride));
    return col;
}
