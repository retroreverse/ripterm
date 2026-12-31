/* Send modem text, including quoted NULs. */

extern char far *ComPort;  /* Com port shared across routines */

/* Send modem text, including quoted NULs. */
void far SendControl(char far *text)
{
    for (; (*(char far *)text) != 0; (*(int *)(char *)&text)++) {
        if (((*(char far *)text) == 94 || (*(char far *)text) == 96) &&
            (*(char far *)(text + 1)) == 64) {
            ((int (far *)())(*(long far *)(ComPort + 26)))(ComPort, 0);
            (*(int *)(char *)&text)++;  /* skip the quoted NUL */
        } else {
            ((int (far *)())(*(long far *)(ComPort + 26)))(ComPort, (*(signed
                char far *)text));
        }
    }
}
