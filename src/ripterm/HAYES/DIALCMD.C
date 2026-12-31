/* Dial command. */

extern char HayesTxtAtdp3[];  /* Display text for DialCommand */
extern char HayesTxtAtdt3[];  /* Display text for DialCommand */
extern char HayesTxtAtd3[];  /* Display text for DialCommand */
extern char HayesTxtSemi[];  /* Display text for DialCommand */
extern int far strcat();
extern int far strcpy();
extern int far WriteCommand();

/* Determine the dial command. Calls WriteCommand. */
int far DialCommand(char far *port, long number)
{
    int result;  /* Result from WriteCommand */
    char buf[50];  /* Passed to strcpy */

    if ((*(int far *)(port + 14)) == 1) {
        strcpy(buf, HayesTxtAtdp3);
    } else {
        if (!(*(int far *)(port + 14))) {
            strcpy(buf, HayesTxtAtdt3);
        } else {
            strcpy(buf, HayesTxtAtd3);
        }
    }
    strcat(buf, number);
    strcat(buf, HayesTxtSemi);
    result = WriteCommand(port, buf, 13);
    if (result >= 0) {
        return 0;
    }
    return result;
}
