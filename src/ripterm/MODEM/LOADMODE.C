/* Load the modem settings and copy the command strings. */

#include <dos.h>

extern char far *Setup;
extern char DefaultPort;
extern char DefaultParity;
extern char DefaultStops;
extern char DefaultBits;
extern unsigned DefaultBaud, DefaultBaudHi;
extern char PortNumber;
extern char Parity;
extern char StopBits;
extern char DataBits;
extern char DefaultDuplex;
extern int DefaultZoom;
extern int DefaultStatus;
extern char DefaultModem;
extern char AnswerString[];
extern char InitString[];
extern char ResetCommand[];
extern char DefaultCrLf;
extern char DialTimeout[];
extern char SetupFont;
extern unsigned BaudRate, BaudRateHi;
extern char FlowFlags;
extern char FieldSelectOff;
extern char ModemInit[];
extern char ModemAnswer[];
extern char ResetString[];
extern char DialTime[];
extern char FullDuplex;
extern char UseModem;
extern char AddCrLf;
extern char DefaultFont;
extern char FlowControl;
extern char VarFlag4;
extern int StatusVisible;
extern int ZoomEnabled;
extern int far strcpy();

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
