/* Prompt for the initial port and printing options. */

extern unsigned char DefaultPort;
extern long DefaultBaud;
extern unsigned char FirstuseFlag;
extern char FirstuseTxtText2[];
extern char FirstuseTxtWelcomeRiptermOrd[];
extern char FirstuseTxtPossibleWeNeedKno[];
extern char FirstuseTxtCommunicationPort[];
extern char FirstuseTxtIfYouWishAbortThi[];
extern char FirstuseTxtEnterModemPortOr[];
extern char FirstuseTxtPleaseEnterSpeedY[];
extern char FirstuseTxt30012002400480096[];
extern char FirstuseTxtEnterBaudRateOr[];
extern char FirstuseTxtInvalidBaudRate[];
extern char FirstuseTxtSetupSaved[];
extern char FirstuseTxtHitAnyKeyContinue[];

void far clrscr(void);
int far cprintf(const char far *fmt, ...);
int far EditKey(void);
void far SetupPrinter(int mode);
void far Quit(int code);
void far textcolor(int color);

long far AskNumber(char far *prompt, long minVal, long maxVal) {}

void far FirstSetup(void)
{
    long port;
    int valid;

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
