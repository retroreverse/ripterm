/* Store modem. */

extern char DefaultPort;
extern char DefaultParity;
extern char DefaultStops;
extern char DefaultBits;
extern long DefaultBaud;
extern int PortNumber;
extern int Parity;
extern int StopBits;
extern int DataBits;
extern int ConfigLf;
extern int ConfigZero;
extern int DefaultDuplex;
extern int DefaultZoom;
extern int DefaultStatus;
extern int DefaultModem;
extern char AnswerString[];
extern char InitString[];
extern char ResetCommand[];
extern int DefaultCrLf;
extern char DialTimeout[];
extern int SetupFont;
extern long BaudRate;
extern int FlowFlags;
extern char ModemInit[];
extern char ModemAnswer[];
extern char ResetString[];
extern char DialTime[];
extern char FullDuplex;
extern char UseModem;
extern char AddCrLf;
extern char DefaultFont;
extern char FlowControl;
extern int StatusVisible;
extern int ZoomEnabled;
extern int far strcpy();

void far StoreModem(void)
{
    PortNumber = DefaultPort;
    Parity = DefaultParity;
    StopBits = DefaultStops;
    DataBits = DefaultBits;
    BaudRate = DefaultBaud;
    ConfigLf = 10;
    ConfigZero = 0;
    DefaultDuplex = FullDuplex;
    DefaultZoom = ZoomEnabled;
    DefaultStatus = StatusVisible;
    DefaultModem = UseModem;
    DefaultCrLf = AddCrLf;
    SetupFont = DefaultFont;
    FlowFlags = FlowControl;
    strcpy(AnswerString, ModemInit);
    strcpy(InitString, ModemAnswer);
    strcpy(ResetCommand, ResetString);
    strcpy(DialTimeout, DialTime);
}
