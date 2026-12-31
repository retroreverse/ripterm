/* Append number. */

extern int far itoa();
extern int far strcat();

void far AppendNumber(long text, int number)
{
    char buf[12];

    itoa(number, buf, 10);
    strcat(text, buf);
}
