/* Button label. */

/* Local call target for BCC. The object joiner resolves PaintLabel in its own module. */
int far PaintLabel() { }

/* Handle button label. Calls PaintLabel. */
void far ButtonLabel(long data, long value, long target, long source, long
    offset, int size)
{
    PaintLabel(data, 0, value, target, source, 1, offset, size, 0);
}
