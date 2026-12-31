/* Kermit attributes. */

extern long far atol();
extern int far strncpy();

/* Local call target for BCC. The object joiner resolves KParseDate in its own module. */
int far KParseDate() { }

/* Handle the Kermit attributes step. Calls KParseDate. */
void far KAttributes(char far *transfer)
{
    int value, pos;  /* Current position */
    char far *cursor;  /* Current position */
    char buf[90];  /* Passed to strncpy */

    cursor = (*(char far * far *)(transfer + 32)) + 4;
    value = (*(int far *)(transfer + 50));
    for (; value > 0; (*(int *)(char *)&cursor) += pos + 2, value -= pos + 2) {
        strncpy(buf, cursor + 2, (pos = (*(signed char far *)(cursor + 1)) -
            32));
        (*(char *)&buf[pos]) = 0;
        switch ((*(signed char far *)cursor)) {
        case 49:
            (*(long far *)(transfer + 16)) = atol(buf);
            break;
        case 35:
            KParseDate(transfer, buf);
            break;
        }
    }
}
