/* Load fields. */

extern char far *Buttons;  /* Buttons shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */
extern char SavfieldTxtRipfieldSav[];  /* Display text for LoadFields */
extern int far close();
extern int far open();
extern int far unlink();
extern int far FreeRipFields();
extern int far read();

/* Local call target for BCC. The object joiner resolves ReadField in its own module. */
int far ReadField() { }

/* Process field events for the load dialog. Calls FreeRipFields and ReadField. */
int far LoadFields(void)
{
    int value;  /* Result from open */
    int temp;
    int temp2;

    temp2 = -1;
    FreeRipFields();
    if ((value = open(SavfieldTxtRipfieldSav, -32767)) == (-1)) {
        return 0;
    }
    if ((read(value, (char far *)&temp2, 2)) != 2 || temp2 < 0 || temp2 >
        128) {
    doclose:;
        close(value);
        unlink(SavfieldTxtRipfieldSav);
        return 0;
    }
    temp = 0;
    if (temp < temp2) {
        do {
            if ((read(value, Buttons + (temp * 72), 72)) != 72) {
                goto doclose;
            }
            if (!(ReadField(value, Buttons + (temp * 72) + 19))) {
                (*(long far *)(Buttons + (temp * 72) + 19)) = 0L;
            resume:;
                (*(long far *)(Buttons + (temp * 72) + 23)) = 0L;
            resume2:;
                (*(long far *)(Buttons + (temp * 72) + 51)) = 0L;
            resume3:;
                (*(long far *)(Buttons + (temp * 72) + 59)) = 0L;
                goto doclose;
            }
            if (!(ReadField(value, Buttons + (temp * 72) + 23))) {
                goto resume;
            }
            if (!(ReadField(value, Buttons + (temp * 72) + 51))) {
                goto resume2;
            }
            if (!(ReadField(value, Buttons + (temp * 72) + 59))) {
                goto resume3;
            }
            ButtonCount = (*(char *)(char *)&temp) + 1;
        } while ((++temp) < temp2);
    }
    close(value);
    return 1;
}
