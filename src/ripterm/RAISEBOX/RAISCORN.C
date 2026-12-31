/* Raised corners. */

extern int far BoxCorners();

void far RaisedCorners(long start, long corner)
{
    BoxCorners(start, corner, 15, 8);
}
