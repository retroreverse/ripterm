/* Raised corners. */

extern int far BoxCorners();

/* Handle raised corners. Calls BoxCorners. */
void far RaisedCorners(long start, long corner)
{
    BoxCorners(start, corner, 15, 8);
}
