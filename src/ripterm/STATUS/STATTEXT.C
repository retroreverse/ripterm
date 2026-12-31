/* Show connection, logging and line settings. */

extern long Version;
extern int PortNumber;
extern int Parity;
extern int StopBits;
extern int DataBits;
extern long BaudRate;
extern int PrinterPort;
extern char FullDuplex;
extern long LogFile;
extern char LogPaused;
extern int PrintEcho;
extern char StatusTxtF1Help[];
extern char StatusTxtF10Menu[];
extern char StatusTxtPaused[];
extern char PrinterFormat[];
extern char StatusTxtRipscrip[];
extern char LineFormat[];
extern char PortFormat[];
extern char VersionFormat[];
extern char LogName[];
extern int MaxY;
extern int MaxX;
extern int far outtextxy();
extern int far setcolor();
extern int far settextjustify();
extern int far sprintf();
extern int far SystemFace();

int far StatusDivider() { }
int far LinkStatus() { }

void far StatusText(void)
{
    char buf[30];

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
