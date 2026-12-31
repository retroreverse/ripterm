/* Pause for half a second at each tilde. */

extern void far delay();
extern void far SendControl();

void far SendDial(char far *dial)
{
    char far *start = dial;

    while (*dial) {
        if (*dial == '~') {
            *dial = 0;
            SendControl(start);
            dial++;
            start = dial;
            delay(500);
            if (!*dial)
                return;
        } else {
            dial++;
        }
    }
    SendControl(start);
}
