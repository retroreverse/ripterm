/* Beveled frame. */

extern int far RaiseEdge();
extern int far SunkenRim();

/* Draw frame. Calls RaiseEdge and SunkenRim. */
void far DrawFrame(long start, long corner, int width, int height)
{
    RaiseEdge(start, corner, width, height);
    SunkenRim((*(int *)(char *)&start) - width, (*(int *)((char *)&start +
        2)) - height, (*(int *)(char *)&corner) + width, (*(int *)((char
        *)&corner + 2)) + height);
}
