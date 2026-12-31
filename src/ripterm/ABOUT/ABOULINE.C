/* About lines. */

extern int far line();
extern int far setcolor();
extern int far setlinestyle();

/* Alternate complementary line masks to shade the About panel. */
void far AboutLines(int value, int count, int limit, int mode, int flags, int
    size)
{
    while (count <= mode) {
        if (count % 2) {
            setlinestyle(4, -21846, 1);
            setcolor(flags);
            line(value, count, limit, count);
            setlinestyle(4, 21845, 1);
        } else {
            setlinestyle(4, 21845, 1);
            setcolor(flags);
            line(value, count, limit, count);
            setlinestyle(4, -21846, 1);
        }
        setcolor(size);
        line(value, count, limit, count);
        count++;
    }
}
