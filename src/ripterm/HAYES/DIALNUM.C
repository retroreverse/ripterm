/* Dial number. */

extern char HayesTxtAtdp[];
extern char HayesTxtAtdt[];
extern char HayesTxtAtd[];
extern int far strcat();
extern int far strcpy();
extern int far WriteCommand();

int far DialNumber(char far *port, long number)
{
    int result;
    char buf[50];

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
