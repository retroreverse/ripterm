/* Button label. */

int far PaintLabel() { }

void far ButtonLabel(long data, long value, long target, long source, long
    offset, int size)
{
    PaintLabel(data, 0, value, target, source, 1, offset, size, 0);
}
