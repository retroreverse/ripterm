/* Print entry. */

extern char far *HostBuffer;
extern int PrintListMode;
extern char PhoneioFmtD[];
extern char PrintEntryValue[];
extern char PhoneioTxtBlank[];
extern char PhoneioFmt2020S2020S6LdDCDD4[];
extern char PhoneioFmt2D[];
extern char PhoneioFmt02D[];
extern char PhoneioFmtHostName2424STelep[];
extern int KeyCode;
extern int far bioskey();
extern int far sprintf();
extern int far strlen();
extern long far Format();

int far PrintEntry(long entry, char far *dest)
{
    int value, j;
    char buf[4];
    char buf2[2];

    if ((*(int far *)(dest + 76))) {
        sprintf(buf2, PhoneioFmtD, (((*(int far *)(dest + 76)) >> 9) & 127) +
            1980);
    } else {
        sprintf(buf2, PrintEntryValue);
    }
    if (dest) {
        if (PrintListMode) {
            sprintf(HostBuffer, PhoneioFmt2020S2020S6LdDCDD4, dest, dest + 25,
                (*(long far *)(dest + 52)), (*(signed char far *)(dest + 56)),
                ((*(char far *)(dest + 58)) == 0 ? 78 : ((*(char far *)(dest
                + 58)) == 1 ? 79 : 69)), (*(signed char far *)(dest + 57)),
                (*(int far *)(dest + 50)), ((*(long far *)(dest + 72)) >
                9999L ? 9999L : (*(long far *)(dest + 72))), ((*(int far
                *)(dest + 76)) ? Format(PhoneioFmt2D, ((*(int far *)(dest +
                76)) >> 5) & 15) : PhoneioTxtBlank), ((*(int far *)(dest +
                76)) ? Format(PhoneioFmt02D, (*(int far *)(dest + 76)) & 31)
                : PhoneioTxtBlank), buf, ((*(char far *)(dest + 80)) != 0 ?
                89 : 78), dest + 59);
        } else {
            sprintf(HostBuffer, PhoneioFmtHostName2424STelep, dest, dest + 25,
                (*(long far *)(dest + 52)), (*(signed char far *)(dest + 56)),
                ((*(char far *)(dest + 58)) == 0 ? 78 : ((*(char far *)(dest
                + 58)) == 1 ? 79 : 69)), (*(signed char far *)(dest + 57)),
                (*(int far *)(dest + 50)), dest + 59, (*(long far *)(dest +
                72)), ((*(int far *)(dest + 76)) ? Format(PhoneioFmt02D,
                ((*(int far *)(dest + 76)) >> 5) & 15) : PhoneioTxtBlank),
                ((*(int far *)(dest + 76)) ? Format(PhoneioFmt02D, (*(int far
                *)(dest + 76)) & 31) : PhoneioTxtBlank), buf);
        }
        value = strlen(HostBuffer);
        j = 0;
        while (j < value) {
            if (((KeyCode = bioskey(1)) & 255) == 27) {
                bioskey(0);
                return 0;
            }
            if (!(((int (far *)())entry)((*(signed char far *)(HostBuffer +
                j))))) {
                return 0;
            }
            j++;
        }
    }
    return 1;
}
