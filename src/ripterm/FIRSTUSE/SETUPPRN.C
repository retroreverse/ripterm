/* Setup printer. */

extern int PrinterPort;  /* Printer port shared across routines */
extern char FirstuseTxtText2[];  /* Display text for FirstSetup */
extern char FirstuseTxtSetupSaved[];  /* Display text for FirstSetup */
extern char FirstuseTxtHitAnyKeyContinue[];  /* Display text for FirstSetup */
extern char FirstuseTxtRiptermAlsoAllows[];  /* Display text for SetupPrinter */
extern char FirstuseTxtAsWellAsSessionLo[];  /* Display text for SetupPrinter */
extern char FirstuseTxtUsingMarshallDudl[];  /* Display text for SetupPrinter */
extern char FirstuseTxtNeedsKnowWhatPort[];  /* Display text for SetupPrinter */
extern char FirstuseTxtPrinterAreLpt1Thr[];  /* Display text for SetupPrinter */
extern char FirstuseTxtPrinterConnectedI[];  /* Display text for SetupPrinter */
extern char FirstuseTxtHavePrinterServic[];  /* Display text for SetupPrinter */
extern char FirstuseTxtEnterPrinterPortO[];  /* Display text for SetupPrinter */
extern int far clrscr();
extern int far cprintf();
extern int far textcolor();
extern int far EditKey();

/* Local call target for BCC. The object joiner resolves AskNumber in its own module. */
long far AskNumber() { }

/* Setup printer. Calls AskNumber and EditKey. */
void far SetupPrinter(int value)
{
    long offset;  /* Result from AskNumber */

    clrscr();
    textcolor(7);
    cprintf(FirstuseTxtRiptermAlsoAllows);
    cprintf(FirstuseTxtAsWellAsSessionLo);
    cprintf(FirstuseTxtUsingMarshallDudl);
    cprintf(FirstuseTxtNeedsKnowWhatPort);
    cprintf(FirstuseTxtPrinterAreLpt1Thr);
    cprintf(FirstuseTxtPrinterConnectedI);
    cprintf(FirstuseTxtHavePrinterServic);
    cprintf(FirstuseTxtText2);
    offset = AskNumber(FirstuseTxtEnterPrinterPortO, 0L, 3L);
    if (!offset) {
        PrinterPort = -1;
    } else {
        PrinterPort = (*(int *)(char *)&offset);
    }
    if (value) {
        textcolor(15);
        cprintf(FirstuseTxtSetupSaved);
        textcolor(7);
        cprintf(FirstuseTxtHitAnyKeyContinue);
        EditKey();
    }
}
