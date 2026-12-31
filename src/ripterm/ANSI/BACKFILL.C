/* Back fill. */

extern int far setfillstyle();

/* Fill back. Calls setfillstyle. */
void far BackFill(int color)
{
    if (!color) {
        setfillstyle(0, color);
        return;
    }
    setfillstyle(1, color);
}
