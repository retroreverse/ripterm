/* Show connection, logging and line settings. */

extern long Version;  /* Version shared across routines */
extern int PortNumber;  /* Port number shared across routines */
extern int Parity;  /* Parity shared across routines */
extern int StopBits;  /* Stop bits shared across routines */
extern int DataBits;  /* Data bits shared across routines */
extern long BaudRate;  /* Baud rate shared across routines */
extern int PrinterPort;  /* Printer port shared across routines */
extern char FullDuplex;  /* Full duplex shared across routines */
extern long LogFile;  /* Log file shared across routines */
extern char LogPaused;  /* Log paused shared across routines */
extern int PrintEcho;  /* Print echo shared across routines */
extern char StatusTxtF1Help[];  /* Display text for StatusText */
extern char StatusTxtF10Menu[];  /* Display text for StatusText */
extern char StatusTxtPaused[];  /* Display text for StatusText */
extern char PrinterFormat[];  /* Referenced by StatusText */
extern char StatusTxtRipscrip[];  /* Display text for StatusText */
extern char LineFormat[];  /* Referenced by StatusText */
extern char PortFormat[];  /* Referenced by StatusText */
extern char VersionFormat[];  /* Referenced by StatusText */
extern char LogName[];  /* Shared by Capture and StatusText */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far outtextxy();
extern int far setcolor();
extern int far settextjustify();
extern int far sprintf();
extern int far SystemFace();

/* Local call target for BCC. The object joiner resolves StatusDivider in its own module. */
int far StatusDivider() { }
/* Local call target for BCC. The object joiner resolves LinkStatus in its own module. */
int far LinkStatus() { }

/* Show connection, logging and line settings. Uses SystemFace and LinkStatus. */
void far StatusText(void)
{
    char buf[30];  /* Passed to sprintf */

    SystemFace();
    settextjustify(0, 0);
    setcolor(0);
    outtextxy(12, MaxY - 1, StatusTxtF1Help);
    StatusDivider(77);
    outtextxy(88, MaxY - 1, StatusTxtF10Menu);
    StatusDivider(161);
    if (LogFile) {
        setcolor(1);
        if (LogPaused != 0) {
            outtextxy(173, MaxY - 1, StatusTxtPaused);
        } else {
            outtextxy(173, MaxY - 1, LogName);
        }
        setcolor(0);
    } else {
        if (PrintEcho && PrinterPort >= 1) {
            setcolor(1);
            sprintf(buf, PrinterFormat, PrinterPort);
            outtextxy(173, MaxY - 1, buf);
        } else {
            outtextxy(173, MaxY - 1, StatusTxtRipscrip);
        }
    }
    StatusDivider(247);
    sprintf(buf, LineFormat, BaudRate, (!Parity ? 78 : (Parity == 1 ? 79 :
        69)), DataBits, StopBits, (FullDuplex != 0 ? 70 : 72));
    if (BaudRate > 100000L) {
        outtextxy(251, MaxY - 1, buf);
    } else {
        if (BaudRate > 9999L) {
            outtextxy(255, MaxY - 1, buf);
        } else {
            outtextxy(259, MaxY - 1, buf);
        }
    }
    StatusDivider(365);
    sprintf(buf, PortFormat, PortNumber);
    outtextxy(377, MaxY - 1, buf);
    StatusDivider(418);
    sprintf(buf, VersionFormat, Version);
    outtextxy(430, MaxY - 1, buf);
    StatusDivider(MaxX - 78);
    LinkStatus();
}
