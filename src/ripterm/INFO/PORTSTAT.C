/* Port status. */

extern int PortNumber;  /* Port number shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextBottom;  /* Text bottom shared across routines */
extern char AutoWrap;  /* Auto wrap shared across routines */
extern char InfoFmtComD16550SWinDDDDW[];  /* Format template for PortStatus */
extern char InfoTxtPresent[];  /* Display text for PortStatus */
extern char InfoTxtNone[];  /* Display text for PortStatus */
extern int far PortError();
extern int far Message();

/* Handle port status. Calls Message and PortError. */
void far PortStatus(void)
{
    Message(-1, InfoFmtComD16550SWinDDDDW, PortNumber, ((PortError(PortNumber
        - 1, 24)) > 0 ? InfoTxtPresent : InfoTxtNone), TextLeft, TextTop,
        TextRight, TextBottom, AutoWrap);
}
