/* Lower edge. */

/* Local call target for BCC. The object joiner resolves Bevel in its own module. */
int far Bevel() { }

/* Handle lower edge. Calls Bevel. */
void far LowerEdge(long start, long corner, long width)
{
    Bevel(start, corner, width, 8, 15, 7, 1);
}
