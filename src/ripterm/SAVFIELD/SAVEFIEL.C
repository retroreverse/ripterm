/* Save fields. */

extern char far *Buttons;  /* Buttons shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */
extern char SavfieldTxtRipfieldSav[];  /* Display text for LoadFields */
extern int far close();
extern int far open();
extern int far unlink();
extern int far write();

/* Local call target for BCC. The object joiner resolves WriteField in its own module. */
int far WriteField() { }

/* Process field events for the save dialog. Calls WriteField. */
int far SaveFields(void)
{
    int value, j;  /* Result from open */
    int temp;

    temp = ButtonCount;
    if ((value = open(SavfieldTxtRipfieldSav, -31998, 384)) == (-1)) {
        return 0;
    }
    if ((write(value, (char far *)&temp, 2)) != 2) {
    doclose:;
        close(value);
        unlink(SavfieldTxtRipfieldSav);
        return 0;
    }
    j = 0;
    while (ButtonCount > j) {
        if ((write(value, Buttons + (j * 72), 72)) != 72 ||
            !(WriteField(value, (*(long far *)(Buttons + (j * 72) + 19)))) ||
            !(WriteField(value, (*(long far *)(Buttons + (j * 72) + 23)))) ||
            !(WriteField(value, (*(long far *)(Buttons + (j * 72) + 51)))) ||
            !(WriteField(value, (*(long far *)(Buttons + (j * 72) + 59))))) {
            goto doclose;
        }
        j++;
    }
    close(value);
    return 1;
}
