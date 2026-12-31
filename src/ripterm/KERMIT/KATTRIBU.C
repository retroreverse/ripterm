/* Kermit attributes. */

extern long far atol();
extern int far strncpy();

int far KParseDate() { }

void far KAttributes(char far *transfer)
{
    int value, pos;
    char far *cursor;
    char buf[90];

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
