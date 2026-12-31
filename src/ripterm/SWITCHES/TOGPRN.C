/* Switch printer echo and update the status line. */

extern int *Setup;  /* Setup shared across routines */
extern int PrintEcho, PrintRemaining;  /* Used together in DoEscape */
extern char SwitchesFmtSessionLoggingPri[];  /* Format template for TogglePrinter */
extern char SwitchesTxtEnabled2[], SwitchesTxtDisabled2[];  /* Used together in TogglePrinter */
extern int far CheckPrinter(void);
extern void far EchoPrinter(int);
extern void far DrawStatus(void);
extern void far Message(int, char *, ...);

/* Switch printer echo and update the status line. Uses CheckPrinter and Message. */
void far TogglePrinter(void)
{
    if (!CheckPrinter()) {
        Setup[22] = 0;
        PrintEcho = 0;
        return;
    }
    if (PrintEcho)
        EchoPrinter('\n');
    PrintEcho = !PrintEcho;
    Setup[22] = PrintEcho;
    PrintRemaining = -1;
    DrawStatus();
    Message(-1, SwitchesFmtSessionLoggingPri,
            PrintEcho ? SwitchesTxtEnabled2 : SwitchesTxtDisabled2);
}
