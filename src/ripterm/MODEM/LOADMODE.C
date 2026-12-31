/* Load the modem settings and copy the command strings. */

#include <dos.h>

extern char far *Setup;  /* Setup shared across routines */
extern char DefaultPort;  /* Default port shared across routines */
extern char DefaultParity;  /* Default parity shared across routines */
extern char DefaultStops;  /* Default stops shared across routines */
extern char DefaultBits;  /* Default bits shared across routines */
extern unsigned DefaultBaud, DefaultBaudHi;  /* Used together in GetModem */
extern char PortNumber;  /* Port number shared across routines */
extern char Parity;  /* Parity shared across routines */
extern char StopBits;  /* Stop bits shared across routines */
extern char DataBits;  /* Data bits shared across routines */
extern char DefaultDuplex;  /* Default duplex shared across routines */
extern int DefaultZoom;  /* Default zoom shared across routines */
extern int DefaultStatus;  /* Default status shared across routines */
extern char DefaultModem;  /* Default modem shared across routines */
extern char AnswerString[];  /* Answer string shared across routines */
extern char InitString[];  /* Initialize string shared across routines */
extern char ResetCommand[];  /* Reset command shared across routines */
extern char DefaultCrLf;  /* Default cr lf shared across routines */
extern char DialTimeout[];  /* Dial timeout shared across routines */
extern char SetupFont;  /* Setup font shared across routines */
extern unsigned BaudRate, BaudRateHi;  /* Used together in LoadModem */
extern char FlowFlags;  /* Flow flags shared across routines */
extern char FieldSelectOff;  /* Field select off shared across routines */
extern char ModemInit[];  /* Modem initialize shared across routines */
extern char ModemAnswer[];  /* Modem answer shared across routines */
extern char ResetString[];  /* Reset string shared across routines */
extern char DialTime[];  /* Dial time shared across routines */
extern char FullDuplex;  /* Full duplex shared across routines */
extern char UseModem;  /* Use modem shared across routines */
extern char AddCrLf;  /* Add cr lf shared across routines */
extern char DefaultFont;  /* Default font shared across routines */
extern char FlowControl;  /* Flow control shared across routines */
extern char VarFlag4;  /* Variable flag 4 shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern int ZoomEnabled;  /* Zoom enabled shared across routines */
extern int far strcpy();

/* Load the modem settings and copy the command strings. Calls strcpy. */
void far LoadModem(void)
{
    DefaultPort = PortNumber;
    DefaultParity = Parity;
    DefaultStops = StopBits;
    DefaultBits = DataBits;
    _AX = BaudRateHi;
    _DX = BaudRate;
    DefaultBaudHi = _AX;
    DefaultBaud = _DX;
    FullDuplex = DefaultDuplex;
    ZoomEnabled = DefaultZoom;
    UseModem = DefaultModem;
    AddCrLf = DefaultCrLf;
    DefaultFont = SetupFont;
    FlowControl = FlowFlags;
    VarFlag4 = (char)(!FieldSelectOff);
    strcpy(ModemInit, AnswerString);
    strcpy(ModemAnswer, InitString);
    strcpy(ResetString, ResetCommand);
    strcpy(DialTime, DialTimeout);
    StatusVisible = DefaultStatus;
    (*(int far *)(Setup + 8)) = StatusVisible;
}
