/* Dial reverse. */

extern char HayesTxtAtdp2[];  /* Display text for DialReverse */
extern char HayesTxtAtdt2[];  /* Display text for DialReverse */
extern char HayesTxtAtd2[];  /* Display text for DialReverse */
extern char HayesTxtR[];  /* Display text for DialReverse */
extern int far strcat();
extern int far strcpy();
extern int far WriteCommand();

/* Determine the dial reverse. Calls WriteCommand. */
int far DialReverse(char far *port, long number)
{
    int result;  /* Result from WriteCommand */
    char buf[50];  /* Passed to strcpy */

    if ((*(int far *)(port + 14)) == 1) {
        strcpy(buf, HayesTxtAtdp2);
    } else {
        if (!(*(int far *)(port + 14))) {
            strcpy(buf, HayesTxtAtdt2);
        } else {
            strcpy(buf, HayesTxtAtd2);
        }
    }
    strcat(buf, number);
    strcat(buf, HayesTxtR);
    result = WriteCommand(port, buf, 13);
    if (result >= 0) {
        return 0;
    }
    return result;
}
