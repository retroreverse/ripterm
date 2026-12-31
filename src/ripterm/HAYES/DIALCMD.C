/* Dial command. */

extern char HayesTxtAtdp3[];
extern char HayesTxtAtdt3[];
extern char HayesTxtAtd3[];
extern char HayesTxtSemi[];
extern int far strcat();
extern int far strcpy();
extern int far WriteCommand();

int far DialCommand(char far *port, long number)
{
    int result;
    char buf[50];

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
