/* Read the setup file or prepare the first session. */

extern char DefaultPort;
extern char DefaultParity;
extern char DefaultStops;
extern char DefaultBits;
extern long DefaultBaud;
extern char PortNumber[];
extern char Parity;
extern char StopBits;
extern char DataBits;
extern int LoadConfigValue;
extern char DefaultDuplex;
extern int DefaultZoom;
extern char DefaultModem;
extern char AnswerString[];
extern char InitString[];
extern char ResetCommand[];
extern char DefaultCrLf;
extern char DialTimeout[];
extern int LoadConfigValue2;
extern int LoadConfigValue3;
extern char SetupFont;
extern long BaudRate;
extern char FlowFlags;
extern char DataSecurity;
extern int Com3Addr;
extern int Com4Addr;
extern char PrefixA[];
extern char PrefixB[];
extern char PrefixC[];
extern char SuffixA[];
extern char SuffixB[];
extern char SuffixC[];
extern char FieldSelectOff;
extern int PrinterPort;
extern int LoadConfigValue4;
extern char AboutFlag;
extern char AboutFlag2;
extern char AboutFlag3;
extern char TermTxtBackspace2;
extern int GraphicsMode;
extern char ModemInit[];
extern char ModemAnswer[];
extern char ResetString[];
extern char DialTime[];
extern char FullDuplex;
extern char UseModem;
extern char AddCrLf;
extern char DefaultFont;
extern char FlowControl;
extern char CmdlineFlag2;
extern char ConfigFile[];
extern char VarFlag4;
extern int ShowAbout;
extern int SavePending;
extern char ConfigTxtRiptermCnf[];
extern char ConfigTxtRb[];
extern char ConfigTxtDefaultSetupSavedT[];
extern char ConfigTxtDefaultSetupSaved[];
extern char ConfigTxtAtdt[];
extern char ConfigTxtAtdp[];
extern char ConfigTxtAtdt9[];
extern char ConfigTxtM[];
extern char ConfigTxtCorruptConfigurati[];
extern char ConfigTxtCorruptConfigurati2[];
extern char ConfigTxtTryDeletingRipterm[];
extern int ZoomEnabled;
extern int far cprintf();
extern int far delay();
extern int far fclose();
extern int far filelength();
extern long far fopen();
extern int far fread();
extern int far movmem();
extern int far strcmp();
extern int far strcpy();
extern int far textcolor();
extern int far DosEnvironment();
extern int far Message();
extern int far FirstSetup();
extern int far SetupPrinter();
extern int far LoadModem();
extern int far Quit();

int far SaveConfig() { }

void far LoadConfig(void)
{
    int value;
    char far *cursor;
    char far *cursor2;
    char buf[512];

    if (CmdlineFlag2 != 0) {
        cursor2 = ConfigFile;
    } else {
    resume:;
        cursor2 = ConfigTxtRiptermCnf;
    }
    if (!(cursor = (char far *)fopen(cursor2, ConfigTxtRb))) {
        if (strcmp(cursor2, ConfigTxtRiptermCnf)) {
            goto resume;
        }
        if (!GraphicsMode) {
            FirstSetup();
        }
        DataSecurity = 1;
        if ((DosEnvironment()) > 0) {
            LoadConfigValue2 = 3;
            LoadConfigValue3 = 3;
            Com3Addr = 12832;
            Com4Addr = 12840;
        }
        if (SaveConfig()) {
            if (GraphicsMode) {
                Message(307, ConfigTxtDefaultSetupSavedT);
            } else {
                textcolor(14);
                cprintf(ConfigTxtDefaultSetupSaved);
                delay(500);
            }
        }
        ShowAbout = 1;
    } else {
        value = filelength((*(signed char far *)(cursor + 4)));
        if ((fread(buf, value, 1, cursor)) == 1) {
            movmem(buf, PortNumber, value);
            DefaultPort = (*(char *)PortNumber);
            DefaultParity = Parity;
            DefaultStops = StopBits;
            DefaultBits = DataBits;
            DefaultBaud = BaudRate;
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
        }
        if ((*(unsigned int *)&LoadConfigValue) > 0) {
            BaudRate = (long)(unsigned)LoadConfigValue;
            LoadConfigValue = 0;
            fclose(cursor);
            SaveConfig();
            ShowAbout = 1;
        } else {
            if (value == 256) {
                fclose(cursor);
                strcpy(PrefixA, ConfigTxtAtdt);
                strcpy(PrefixB, ConfigTxtAtdp);
                strcpy(PrefixC, ConfigTxtAtdt9);
                strcpy(SuffixA, ConfigTxtM);
                strcpy(SuffixB, ConfigTxtM);
                strcpy(SuffixC, ConfigTxtM);
                SaveConfig();
                ShowAbout = 1;
                goto check;
            }
            if (value == 512) {
                if (LoadConfigValue4 != 3) {
                    fclose(cursor);
                    LoadConfigValue4 = 3;
                    if (!AboutFlag && !AboutFlag2 && !AboutFlag3 &&
                        !TermTxtBackspace2) {
                        AboutFlag = 2;
                        AboutFlag2 = 3;
                        AboutFlag3 = 15;
                        TermTxtBackspace2 = 8;
                    }
                    SaveConfig();
                    ShowAbout = 1;
                    goto check;
                }
                fclose(cursor);
            } else {
                fclose(cursor);
                if (GraphicsMode) {
                    Message(-1, ConfigTxtCorruptConfigurati);
                } else {
                    textcolor(4);
                    cprintf(ConfigTxtCorruptConfigurati2);
                    cprintf(ConfigTxtTryDeletingRipterm);
                    delay(500);
                    Quit(99);
                }
            }
        }
    check:;
        if (!PrinterPort) {
            SetupPrinter(1);
            SavePending = 1;
        }
    }
    LoadModem();
}
