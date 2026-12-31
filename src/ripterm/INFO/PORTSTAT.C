/* Port status. */

extern int PortNumber;
extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextBottom;
extern char AutoWrap;
extern char InfoFmtComD16550SWinDDDDW[];
extern char InfoTxtPresent[];
extern char InfoTxtNone[];
extern int far PortError();
extern int far Message();

void far PortStatus(void)
{
    Message(-1, InfoFmtComD16550SWinDDDDW, PortNumber, ((PortError(PortNumber
        - 1, 24)) > 0 ? InfoTxtPresent : InfoTxtNone), TextLeft, TextTop,
        TextRight, TextBottom, AutoWrap);
}
