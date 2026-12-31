/* Dial field. */

extern int far ColorText();
extern int far RaisedBox();

/* Handle dial field. Calls RaisedBox and ColorText. */
void far DialField(int value, int count, int limit, int mode, int flags, long
    offset)
{
    RaisedBox(value - 1, count - 1, limit + 1, mode + 1);
    ColorText(0, value - flags, count + 3, offset);
}
