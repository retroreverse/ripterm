/* Raise edge. */

/* Local call target for BCC. The object joiner resolves Bevel in its own module. */
int far Bevel() { }

/* Handle raise edge. Calls Bevel. */
void far RaiseEdge(long start, long corner, long width)
{
    Bevel(start, corner, width, 15, 8, 7, 1);
}
