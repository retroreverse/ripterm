/* Send a character to the printer, expanding line feeds. */

extern int PrinterPort;  /* Printer port shared across routines */
extern int far biosprint();

/* Local call target for BCC. The object joiner resolves PrintError in its own module. */
int far PrintError() { }

/* Send a character to the printer, expanding line feeds. Calls PrintError. */
int far PrintChar(int ch)
{
    int status;  /* Result from biosprint */

    if (ch == '\n' && !PrintChar('\r'))
        return 0;
    for (;;) {
        status = biosprint(0, ch, PrinterPort - 1);
        status = PrintError(status);
        if (!status)
            return 0;
        if (status == 1)
            return 1;
    }
}
