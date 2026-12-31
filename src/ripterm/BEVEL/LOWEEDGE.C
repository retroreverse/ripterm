/* Lower edge. */

int far Bevel() { }

void far LowerEdge(long start, long corner, long width)
{
    Bevel(start, corner, width, 8, 15, 7, 1);
}
