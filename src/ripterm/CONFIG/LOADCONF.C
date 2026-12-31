/* Read the setup file or prepare the first session. */

extern char DefaultPort;  /* Default port shared across routines */
extern char DefaultParity;  /* Default parity shared across routines */
extern char DefaultStops;  /* Default stops shared across routines */
extern char DefaultBits;  /* Default bits shared across routines */
extern long DefaultBaud;  /* Default baud shared across routines */
extern char PortNumber[];  /* Port number shared across routines */
extern char Parity;  /* Parity shared across routines */
extern char StopBits;  /* Stop bits shared across routines */
extern char DataBits;  /* Data bits shared across routines */
extern int LoadConfigValue;  /* Referenced by LoadConfig */
extern char DefaultDuplex;  /* Default duplex shared across routines */
extern int DefaultZoom;  /* Default zoom shared across routines */
extern char DefaultModem;  /* Default modem shared across routines */
extern char AnswerString[];  /* Answer string shared across routines */
extern char InitString[];  /* Initialize string shared across routines */
extern char ResetCommand[];  /* Reset command shared across routines */
extern char DefaultCrLf;  /* Default cr lf shared across routines */
extern char DialTimeout[];  /* Dial timeout shared across routines */
extern int LoadConfigValue2;  /* Referenced by LoadConfig */
extern int LoadConfigValue3;  /* Referenced by LoadConfig */
extern char SetupFont;  /* Setup font shared across routines */
extern long BaudRate;  /* Baud rate shared across routines */
extern char FlowFlags;  /* Flow flags shared across routines */
extern char DataSecurity;  /* Data security shared across routines */
extern int Com3Addr;  /* Shared by LoadConfig and InitTerminal */
extern int Com4Addr;  /* Shared by LoadConfig and InitTerminal */
extern char PrefixA[];  /* Prefix a shared across routines */
extern char PrefixB[];  /* Prefix b shared across routines */
extern char PrefixC[];  /* Prefix c shared across routines */
extern char SuffixA[];  /* Suffix a shared across routines */
extern char SuffixB[];  /* Suffix b shared across routines */
extern char SuffixC[];  /* Suffix c shared across routines */
extern char FieldSelectOff;  /* Field select off shared across routines */
extern int PrinterPort;  /* Printer port shared across routines */
extern int LoadConfigValue4;  /* Referenced by LoadConfig */
extern char AboutFlag;  /* Shared by AboutBox and LoadConfig */
extern char AboutFlag2;  /* Shared by AboutBox and LoadConfig */
extern char AboutFlag3;  /* Shared by AboutBox and LoadConfig */
extern char TermTxtBackspace2;  /* Display text for AboutBox */
extern int GraphicsMode;  /* Graphics mode shared across routines */
extern char ModemInit[];  /* Modem initialize shared across routines */
extern char ModemAnswer[];  /* Modem answer shared across routines */
extern char ResetString[];  /* Reset string shared across routines */
extern char DialTime[];  /* Dial time shared across routines */
extern char FullDuplex;  /* Full duplex shared across routines */
extern char UseModem;  /* Use modem shared across routines */
extern char AddCrLf;  /* Add cr lf shared across routines */
extern char DefaultFont;  /* Default font shared across routines */
extern char FlowControl;  /* Flow control shared across routines */
extern char CmdlineFlag2;  /* Cmdline flag 2 shared across routines */
extern char ConfigFile[];  /* Config file shared across routines */
extern char VarFlag4;  /* Variable flag 4 shared across routines */
extern int ShowAbout;  /* Shared by LoadConfig and Terminal */
extern int SavePending;  /* Save pending shared across routines */
extern char ConfigTxtRiptermCnf[];  /* Display text for LoadConfig */
extern char ConfigTxtRb[];  /* Display text for LoadConfig */
extern char ConfigTxtDefaultSetupSavedT[];  /* Display text for LoadConfig */
extern char ConfigTxtDefaultSetupSaved[];  /* Display text for LoadConfig */
extern char ConfigTxtAtdt[];  /* Display text for LoadConfig */
extern char ConfigTxtAtdp[];  /* Display text for LoadConfig */
extern char ConfigTxtAtdt9[];  /* Display text for LoadConfig */
extern char ConfigTxtM[];  /* Display text for LoadConfig */
extern char ConfigTxtCorruptConfigurati[];  /* Display text for LoadConfig */
extern char ConfigTxtCorruptConfigurati2[];  /* Display text for LoadConfig */
extern char ConfigTxtTryDeletingRipterm[];  /* Display text for LoadConfig */
extern int ZoomEnabled;  /* Zoom enabled shared across routines */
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

/* Local call target for BCC. The object joiner resolves SaveConfig in its own module. */
int far SaveConfig() { }

/* Read the setup file or prepare the first session. Uses FirstSetup and LoadModem. */
void far LoadConfig(void)
{
    int value;  /* Result from filelength */
    char far *cursor;  /* Result from fopen */
    char far *cursor2;  /* Local copy of ConfigFile */
    char buf[512];  /* Passed to fread */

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
