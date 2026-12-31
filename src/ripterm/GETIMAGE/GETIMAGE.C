/* Use a small blank area for invalid coordinates. */

extern int far getimage();

/* Use a small blank area for invalid coordinates. Calls getimage. */
void far GetImage(int left, int top, long corner, long buffer)
{
    if (left < 0 || top < 0) {
        getimage(0, 0, 1, 1, buffer);
        return;
    }
    getimage(left, top, corner, buffer);
}
