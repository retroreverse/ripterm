/* Window border animation. */

extern int ZoomEnabled;  /* Zoom enabled shared across routines */
extern int far rectangle();
extern int far setcolor();
extern int far setlinestyle();
extern int far setwritemode();

/* Handle zoom box. Uses setwritemode and rectangle. */
void far ZoomBox(int x, long y, int corner, int width, int height, int ink,
    int option, int state)
{
    int i;
    int temp;
    int temp2;
    int temp3;
    int temp4;

    if (ZoomEnabled) {
        setwritemode(1);
        setcolor(7);
        setlinestyle(1, 0, 1);
        temp = (width - x) / 40;
        temp2 = (height - (*(int *)(char *)&y)) / 40;
        temp3 = (ink - (*(int *)((char *)&y + 2))) / 40;
        temp4 = (option - corner) / 40;
        if (state) {
            i = 0;
            for (; i < 40; rectangle(x + (i * temp), (*(int *)(char *)&y) +
                (i * temp2), (*(int *)((char *)&y + 2)) + (i * temp3), corner
                + (i * temp4)), i++) {
                if (i) {
                    rectangle(x + ((i - 1) * temp), (*(int *)(char *)&y) +
                        ((i - 1) * temp2), (*(int *)((char *)&y + 2)) + ((i -
                        1) * temp3), corner + ((i - 1) * temp4));
                }
            }
            rectangle(x + (temp * 39), (*(int *)(char *)&y) + (temp2 * 39),
                (*(int *)((char *)&y + 2)) + (temp3 * 39), corner + (temp4 *
                39));
        } else {
            i = 39;
            for (; i >= 0; rectangle(x + (i * temp), (*(int *)(char *)&y) +
                (i * temp2), (*(int *)((char *)&y + 2)) + (i * temp3), corner
                + (i * temp4)), i--) {
                if (i < 39) {
                    rectangle(x + ((i + 1) * temp), (*(int *)(char *)&y) +
                        ((i + 1) * temp2), (*(int *)((char *)&y + 2)) + ((i +
                        1) * temp3), corner + ((i + 1) * temp4));
                }
            }
            rectangle(x, y, corner);
        }
        setlinestyle(0, 0, 1);
        setwritemode(0);
    }
}
