/* Scroll history back. */

extern int far FillPlanes();
extern int far MoveRowsDown();
extern int far Trill();

/* Scroll history back. Uses Trill and FillPlanes. */
void far ScrollHistoryBack(int line, int text, int color, long source)
{
    if (color == (*(int *)((char *)&source + 2))) {
        Trill();
    }
    MoveRowsDown(line, text, color, source, 8);
    FillPlanes(line, text, color, (*(int *)(char *)&source), color + 7, 0);
}
