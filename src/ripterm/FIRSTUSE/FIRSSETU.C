/* Prompt for the initial port and printing options. */

extern unsigned char DefaultPort;  /* Default port shared across routines */
extern long DefaultBaud;  /* Default baud shared across routines */
extern unsigned char FirstuseFlag;  /* Shared by FirstSetup and OpenDirectory */
extern char FirstuseTxtText2[];  /* Display text for FirstSetup */
extern char FirstuseTxtWelcomeRiptermOrd[];  /* Display text for FirstSetup */
extern char FirstuseTxtPossibleWeNeedKno[];  /* Display text for FirstSetup */
extern char FirstuseTxtCommunicationPort[];  /* Display text for FirstSetup */
extern char FirstuseTxtIfYouWishAbortThi[];  /* Display text for FirstSetup */
extern char FirstuseTxtEnterModemPortOr[];  /* Display text for FirstSetup */
extern char FirstuseTxtPleaseEnterSpeedY[];  /* Display text for FirstSetup */
extern char FirstuseTxt30012002400480096[];  /* Display text for FirstSetup */
extern char FirstuseTxtEnterBaudRateOr[];  /* Display text for FirstSetup */
extern char FirstuseTxtInvalidBaudRate[];  /* Display text for FirstSetup */
extern char FirstuseTxtSetupSaved[];  /* Display text for FirstSetup */
extern char FirstuseTxtHitAnyKeyContinue[];  /* Display text for FirstSetup */

void far clrscr(void);
int far cprintf(const char far *fmt, ...);
int far EditKey(void);
void far SetupPrinter(int mode);
void far Quit(int code);
void far textcolor(int color);

/* Local call target for BCC. The object joiner resolves AskNumber in its own module. */
long far AskNumber(char far *prompt, long minVal, long maxVal) {}

/* Prompt for the initial port and printing options. Uses AskNumber and EditKey. */
void far FirstSetup(void)
{
    long port;  /* Result from AskNumber */
    int valid;  /* Valid */

    valid = 0;
    FirstuseFlag = 1;
    clrscr();
    textcolor(7);
    cprintf(FirstuseTxtWelcomeRiptermOrd);
    cprintf(FirstuseTxtPossibleWeNeedKno);
    cprintf(FirstuseTxtCommunicationPort);
    cprintf(FirstuseTxtIfYouWishAbortThi);
    port = AskNumber(FirstuseTxtEnterModemPortOr, 0L, 4L);
    if (port == 0)
        Quit(11);
    DefaultPort = (unsigned char)port;
    clrscr();
    textcolor(7);
    cprintf(FirstuseTxtPleaseEnterSpeedY);
    cprintf(FirstuseTxt30012002400480096);
    while (!valid) {
        cprintf(FirstuseTxtText2);
        DefaultBaud = AskNumber(FirstuseTxtEnterBaudRateOr, 0L, 115200L);
        switch (DefaultBaud) {
        case 0L:
            Quit(11);
            break;
        case 300L:
        case 1200L:
        case 2400L:
        case 4800L:
        case 9600L:
        case 19200L:
        case 38400L:
        case 57600L:
        case 115200L:
            valid = 1;
            break;
        default:
            textcolor(12);
            cprintf(FirstuseTxtInvalidBaudRate);
            break;
        }
    }
    SetupPrinter(0);
    textcolor(15);
    cprintf(FirstuseTxtSetupSaved);
    textcolor(7);
    cprintf(FirstuseTxtHitAnyKeyContinue);
    EditKey();
}
