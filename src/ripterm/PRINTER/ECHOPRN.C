/* Echo printer. */

extern char far *Setup;
extern int PrinterPort;
extern int PrintEcho;
extern int PrintRemaining;
extern int far DrawStatus();

int far PrintChar() { }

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
