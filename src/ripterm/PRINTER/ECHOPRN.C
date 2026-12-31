/* Echo printer. */

extern char far *Setup;  /* Setup shared across routines */
extern int PrinterPort;  /* Printer port shared across routines */
extern int PrintEcho;  /* Print echo shared across routines */
extern int PrintRemaining;  /* Print remaining shared across routines */
extern int far DrawStatus();

/* Local call target for BCC. The object joiner resolves PrintChar in its own module. */
int far PrintChar() { }

/* Handle echo printer. Calls DrawStatus and PrintChar. */
void far EchoPrinter(int ch)
{
    if (PrinterPort <= 0 && PrintEcho) {
        PrintEcho = 0;
        PrintRemaining = -1;
        (*(int far *)(Setup + 44)) = 0;
        DrawStatus();
    }
    if (!(PrintChar(ch)) || !PrintRemaining) {
        PrintEcho = 0;
        PrintRemaining = -1;
        (*(int far *)(Setup + 44)) = 0;
        DrawStatus();
    }
    if (PrintRemaining > 0 && (--PrintRemaining) <= 0) {
        PrintEcho = 0;
        PrintRemaining = -1;
        (*(int far *)(Setup + 44)) = 0;
        DrawStatus();
    }
}
