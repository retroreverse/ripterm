/* Install fonts. */

extern char far *MessageBuf;
extern char CmdlineTxtYourRiptermSoftwar[];
extern char CmdlineTxtUseThisSoftwarePro[];
extern char CmdlineTxtEntryDefinedUnderY[];
extern char CmdlineTxtYouCannotExecuteRi[];
extern char CmdlineTxtDoYouWishCreatePro[];
extern char CmdlineTxtY[];
extern char CmdlineTxtSlash[];
extern char CmdlineTxtN[];
extern char CmdlineTxtOr[];
extern char CmdlineTxtX[];
extern char CmdlineTxtExit[];
extern char CmdlineTxtYourRiptermConfigu[];
extern char CmdlineTxtHitAnyKeyLoad[];
extern char CmdlineTxtRipterm[];
extern char InstallFontsData[];
extern char CmdlineTxtFonts2[];
extern int far _setcursortype();
extern int far bioskey();
extern int far clrscr();
extern int far cprintf();
extern int far gets();
extern int far gotoxy();
extern int far mkdir();
extern int far strupr();
extern int far textcolor();
extern int far WarningBell();
extern int far StripEol();
extern int far TrimRight();
extern int far TrimLeft();

int far InstallFonts(void)
{
    for (;;) {
        clrscr();
        textcolor(7);
        cprintf(CmdlineTxtYourRiptermSoftwar);
        cprintf(CmdlineTxtUseThisSoftwarePro);
        cprintf(CmdlineTxtEntryDefinedUnderY);
        textcolor(14);
        cprintf(InstallFontsData);
        textcolor(7);
        cprintf(CmdlineTxtYouCannotExecuteRi);
        textcolor(7);
        cprintf(CmdlineTxtDoYouWishCreatePro);
        textcolor(14);
        cprintf(CmdlineTxtY);
        textcolor(7);
        cprintf(CmdlineTxtSlash);
        textcolor(14);
        cprintf(CmdlineTxtN);
        textcolor(7);
        cprintf(CmdlineTxtOr);
        textcolor(14);
        cprintf(CmdlineTxtX);
        textcolor(7);
        cprintf(CmdlineTxtExit);
        textcolor(15);
        gets(MessageBuf);
        StripEol(MessageBuf);
        TrimRight(MessageBuf);
        TrimLeft(MessageBuf);
        strupr(MessageBuf);
        if (!(*(signed char far *)MessageBuf) || (*(char far *)MessageBuf) ==
            78 || (*(char far *)MessageBuf) == 88 || (*(char far
            *)MessageBuf) == 81) {
            return 0;
        }
        if ((*(char far *)MessageBuf) == 89) {
            break;
        }
        WarningBell();
    }
    mkdir(CmdlineTxtFonts2);
    clrscr();
    textcolor(15);
    cprintf(CmdlineTxtYourRiptermConfigu);
    textcolor(7);
    cprintf(CmdlineTxtHitAnyKeyLoad);
    textcolor(15);
    cprintf(CmdlineTxtRipterm);
    _setcursortype(2);
    do {
    } while (!(bioskey(1)));
    bioskey(0);
    clrscr();
    gotoxy(1, 2);
    _setcursortype(0);
    return 1;
}
