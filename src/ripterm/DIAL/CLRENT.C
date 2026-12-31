/* Clear entry. */

extern int PortNumber;  /* Port number shared across routines */
extern char Parity;  /* Parity shared across routines */
extern char StopBits;  /* Stop bits shared across routines */
extern char DataBits;  /* Data bits shared across routines */
extern char DefaultModem;  /* Default modem shared across routines */
extern long BaudRate;  /* Baud rate shared across routines */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int DialValue4;  /* Shared by ClearEntry and OpenDirectory */
extern long DialValue3;  /* Shared by ClearEntry and OpenDirectory */
extern char ClearEntryFlag3;  /* Referenced by ClearEntry */
extern char ClearEntryFlag2;  /* Referenced by ClearEntry */
extern char ClearEntryFlag;  /* Referenced by ClearEntry */
extern char ClearEntryBuf;  /* Working buffer used by ClearEntry */
extern int far setmem(char far *, int, char);

/* Clear entry. Calls setmem. */
void far ClearEntry(void)
{
    setmem(PhoneEntry, 100, (char)0);
    DialValue3 = BaudRate;
    ClearEntryFlag2 = StopBits;
    ClearEntryFlag3 = DataBits;
    ClearEntryFlag = Parity;
    DialValue4 = PortNumber;
    ClearEntryBuf = DefaultModem;
}
