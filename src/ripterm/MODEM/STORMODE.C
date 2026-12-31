/* Store modem. */

extern char DefaultPort;  /* Default port shared across routines */
extern char DefaultParity;  /* Default parity shared across routines */
extern char DefaultStops;  /* Default stops shared across routines */
extern char DefaultBits;  /* Default bits shared across routines */
extern long DefaultBaud;  /* Default baud shared across routines */
extern int PortNumber;  /* Port number shared across routines */
extern int Parity;  /* Parity shared across routines */
extern int StopBits;  /* Stop bits shared across routines */
extern int DataBits;  /* Data bits shared across routines */
extern int ConfigLf;  /* Referenced by StoreModem */
extern int ConfigZero;  /* Referenced by StoreModem */
extern int DefaultDuplex;  /* Default duplex shared across routines */
extern int DefaultZoom;  /* Default zoom shared across routines */
extern int DefaultStatus;  /* Default status shared across routines */
extern int DefaultModem;  /* Default modem shared across routines */
extern char AnswerString[];  /* Answer string shared across routines */
extern char InitString[];  /* Initialize string shared across routines */
extern char ResetCommand[];  /* Reset command shared across routines */
extern int DefaultCrLf;  /* Default cr lf shared across routines */
extern char DialTimeout[];  /* Dial timeout shared across routines */
extern int SetupFont;  /* Setup font shared across routines */
extern long BaudRate;  /* Baud rate shared across routines */
extern int FlowFlags;  /* Flow flags shared across routines */
extern char ModemInit[];  /* Modem initialize shared across routines */
extern char ModemAnswer[];  /* Modem answer shared across routines */
extern char ResetString[];  /* Reset string shared across routines */
extern char DialTime[];  /* Dial time shared across routines */
extern char FullDuplex;  /* Full duplex shared across routines */
extern char UseModem;  /* Use modem shared across routines */
extern char AddCrLf;  /* Add cr lf shared across routines */
extern char DefaultFont;  /* Default font shared across routines */
extern char FlowControl;  /* Flow control shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern int ZoomEnabled;  /* Zoom enabled shared across routines */
extern int far strcpy();

/* Store modem. Calls strcpy. */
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
