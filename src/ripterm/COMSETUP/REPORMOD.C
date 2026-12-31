/* Reset port mode. */

extern int PortNumber;  /* Port number shared across routines */
extern char SavedMask[];  /* Shared by ResetPortMode and SetPortMode */
extern char SavedFlags[];  /* Shared by ResetPortMode and SetPortMode */
extern char SavedMode[];  /* Shared by ResetPortMode and SetPortMode */
extern char SavedStops[];  /* Shared by ResetPortMode and SetPortMode */
extern char SavedBits[];  /* Shared by ResetPortMode and SetPortMode */
extern char SavedParity[];  /* Shared by ResetPortMode and SetPortMode */
extern char SavedBaud[];  /* Shared by ResetPortMode and SetPortMode */
extern int far PortParam();
extern int far ParseLine(int, char far *, char, int, int, int, int, int);

/* Reset port mode. Calls PortParam and ParseLine. */
void far ResetPortMode(void)
{
    PortParam(PortNumber - 1, SavedBaud, SavedParity, SavedBits, SavedStops,
        SavedMode, SavedFlags, SavedMask);
    (*(long *)SavedFlags) = 0L;
    ParseLine(PortNumber - 1, (*(char far * *)SavedBaud), (*(char
        *)SavedParity), (*(int *)SavedBits), (*(int *)SavedStops), (*(int
        *)SavedMode), (*(int *)SavedFlags), (*(int *)SavedMask));
}
