/* Button color. */

/* Determine the button color. Called by DrawButton and PaintIconButton. */
int far ButtonColor(int color, int pressed, int flags)
{
    if (pressed) {
        if (flags & 1) {
            color = ~color;
            color &= 15;
        }
        if (flags & 2) {
            if (color >= 8) {
                color -= 8;
            } else {
                color += 8;
            }
        }
    }
    return color;
}
