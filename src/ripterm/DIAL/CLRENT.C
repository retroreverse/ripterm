/* Clear entry. */

extern int PortNumber;
extern char Parity;
extern char StopBits;
extern char DataBits;
extern char DefaultModem;
extern long BaudRate;
extern char PhoneEntry[];
extern int DialValue4;
extern long DialValue3;
extern char ClearEntryFlag3;
extern char ClearEntryFlag2;
extern char ClearEntryFlag;
extern char ClearEntryBuf;
extern int far setmem(char far *, int, char);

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
