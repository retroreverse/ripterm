/* Append number. */

extern int far itoa();
extern int far strcat();

/* Append number. Calls itoa and strcat. */
void far AppendNumber(long text, int number)
{
    char buf[12];  /* Working buffer */

    itoa(number, buf, 10);
    strcat(text, buf);
}
