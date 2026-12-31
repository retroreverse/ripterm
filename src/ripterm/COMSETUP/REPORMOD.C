/* Reset port mode. */

extern int PortNumber;
extern char SavedMask[];
extern char SavedFlags[];
extern char SavedMode[];
extern char SavedStops[];
extern char SavedBits[];
extern char SavedParity[];
extern char SavedBaud[];
extern int far PortParam();
extern int far ParseLine(int, char far *, char, int, int, int, int, int);

void far ResetPortMode(void)
{
    PortParam(PortNumber - 1, SavedBaud, SavedParity, SavedBits, SavedStops,
        SavedMode, SavedFlags, SavedMask);
    (*(long *)SavedFlags) = 0L;
    ParseLine(PortNumber - 1, (*(char far * *)SavedBaud), (*(char
        *)SavedParity), (*(int *)SavedBits), (*(int *)SavedStops), (*(int
        *)SavedMode), (*(int *)SavedFlags), (*(int *)SavedMask));
}
