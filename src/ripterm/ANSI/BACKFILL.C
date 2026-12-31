/* Back fill. */

extern int far setfillstyle();

void far BackFill(int color)
{
    if (!color) {
        setfillstyle(0, color);
        return;
    }
    setfillstyle(1, color);
}
