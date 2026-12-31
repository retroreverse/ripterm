/* Send a character to the printer, expanding line feeds. */

extern int PrinterPort;
extern int far biosprint();

int far PrintError() { }

int far PrintChar(int ch)
{
    int status;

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
