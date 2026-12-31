/* Dial reverse. */

extern char HayesTxtAtdp2[];
extern char HayesTxtAtdt2[];
extern char HayesTxtAtd2[];
extern char HayesTxtR[];
extern int far strcat();
extern int far strcpy();
extern int far WriteCommand();

int far DialReverse(char far *port, long number)
{
    int result;
    char buf[50];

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
