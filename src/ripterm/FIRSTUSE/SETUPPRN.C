/* Setup printer. */

extern int PrinterPort;
extern char FirstuseTxtText2[];
extern char FirstuseTxtSetupSaved[];
extern char FirstuseTxtHitAnyKeyContinue[];
extern char FirstuseTxtRiptermAlsoAllows[];
extern char FirstuseTxtAsWellAsSessionLo[];
extern char FirstuseTxtUsingMarshallDudl[];
extern char FirstuseTxtNeedsKnowWhatPort[];
extern char FirstuseTxtPrinterAreLpt1Thr[];
extern char FirstuseTxtPrinterConnectedI[];
extern char FirstuseTxtHavePrinterServic[];
extern char FirstuseTxtEnterPrinterPortO[];
extern int far clrscr();
extern int far cprintf();
extern int far textcolor();
extern int far EditKey();

long far AskNumber() { }

void far SetupPrinter(int value)
{
    long offset;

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
