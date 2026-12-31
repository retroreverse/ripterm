/* Port descriptor lookup. */

extern char PortTable[];  /* Referenced by PortInfo */
extern int ComError;  /* Shared by PortError and PortInfo */

/* Determine the port info. */
long far PortInfo(int number)
{
    if (number < 0 || number >= 35) {
        ComError = -2;
        return 0L;
    }
    if (!(*(long *)&PortTable[number * 14])) {
        ComError = -6;
        return 0L;
    }
    ComError = 0;
    return (*(long *)&PortTable[number * 14]);
}
