/* Dial number. */

extern char HayesTxtAtdp[];  /* Display text for DialNumber */
extern char HayesTxtAtdt[];  /* Display text for DialNumber */
extern char HayesTxtAtd[];  /* Display text for DialNumber */
extern int far strcat();
extern int far strcpy();
extern int far WriteCommand();

/* Determine the dial number. Calls WriteCommand. */
int far DialNumber(char far *port, long number)
{
    int result;  /* Result from WriteCommand */
    char buf[50];  /* Passed to strcpy */

    if ((*(int far *)(port + 14)) == 1) {
        strcpy(buf, HayesTxtAtdp);
    } else {
        if (!(*(int far *)(port + 14))) {
            strcpy(buf, HayesTxtAtdt);
        } else {
            strcpy(buf, HayesTxtAtd);
        }
    }
    strcat(buf, number);
    result = WriteCommand(port, buf, 13);
    if (result >= 0) {
        return 0;
    }
    return result;
}
