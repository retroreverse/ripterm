/* General setup dialog. */

#include "RIPTYPES.H"

char HistoryTextSize[6];  /* Used by EditOptions and GetOptions */
int PrinterText;  /* Used by EditOptions and GetOptions */
char UploadPath[61];  /* Shared by GetOptions and PutOptions */
char DownloadPath[61];  /* Shared by GetOptions and PutOptions */
extern char ButtonImagePart9[];  /* Button image part 9 */
extern char ButtonImagePart10[];  /* Button image part 10 */
extern char OptTxtOk[9];  /* Display text for ok */
extern char OptTxtCancel[9];  /* Display text for cancel */
extern char OptTxtSave[9];  /* Display text for save */
extern char OptTxtHelp[9];  /* Display text for help */
extern char OptTxtStatusBar[23];  /* Display text for status bar */
extern char OptTxtZoomingWindows[23];  /* Display text for zooming windows */
extern char OptTxtEnableBeeps[23];  /* Display text for enable beeps */
extern char OptTxtVt102Emulation[23];  /* Display text for vt102 emulation */
extern char OptTxtShellEmsXms[23];  /* Display text for shell EMS XMS */
extern char OptTxtMouseFieldSelect[23];  /* Display text for mouse field select */
extern char OptTxt101KeyKeyboard[23];  /* Display text for 101 key keyboard */
extern char OptTxtHotKeyMode[23];  /* Display text for hot key mode */
extern char OptTxtDataSecurity[23];  /* Display text for data security */
extern char OptTxtZmodemRecovery[23];  /* Display text for ZMODEM recovery */
extern char OptTxtAutoZmodemDownload[23];  /* Display text for auto ZMODEM download */
extern char OptTxtScrollbackSizeK[22];  /* Display text for scrollback size k */
extern char OptTxtDownloadDir[15];  /* Display text for download directory */
extern char OptTxtUploadDir[15];  /* Display text for upload directory */
extern char OptTxtPrinterPort0None[24];  /* Display text for printer port0 none */
extern char OptTxtForceDtrOnExit[20];  /* Display text for force DTR on exit */
extern char OptTxtAlarmSounds[23];  /* Display text for alarm sounds */
ButtonHead OptOkRect = BUTTON(90, -37, 0);          /* OK */
char far *OptOkPtr = (char far *)&OptTxtOk;  /* Opt ok pointer */
char OptBuf[6] = {0};  /* Opt buffer */
StateButton GetOptionsCtrl = {  /* Referenced by GetOptions */
    PUSH(0, 1), BUTTON(215, -37, 0)                 /* Cancel */
};
char far *OptCancelPtr = (char far *)&OptTxtCancel;  /* Opt cancel pointer */
LabelButton OptCtrl = {  /* Opt ctrl */
    LABEL(0, 0), BUTTON(340, -37, 0)                /* Save */
};
char far *OptSavePtr = (char far *)&OptTxtSave;  /* Opt save pointer */
LabelButton OptCtrl2 = {  /* Opt ctrl 2 */
    LABEL(0, 0), BUTTON(465, -37, 0)                /* Help */
};
char far *OptHelpPtr = (char far *)&OptTxtHelp;  /* Opt help pointer */
LabelField OptCtrl3 = {  /* Opt ctrl 3 */
    LABEL(0, 0), FIELD(500, 55, 3)                  /* History size */
};
char far *OptHistoryTextSizePtr = (char far *)&HistoryTextSize;  /* Opt history text size pointer */
StateIcon OptHistoryTextSizeStyle = {  /* Opt history text size style */
    ENTRY(1, 217), { 176, 36, 0 }                   /* Status bar */
};
char far *OptStatusBarOff = (char far *)&ButtonImagePart9;  /* Opt status bar off */
char far *OptStatusBarOn = (char far *)&ButtonImagePart10;  /* Opt status bar on */
int OptStatusBarPos[2] = {  /* Opt status bar position */
    -1,0};
char far *OptStatusBarCaption = (char far *)&OptTxtStatusBar;  /* Opt status bar caption */
char OptStatusBarKey[6] = {0};  /* Opt status bar key */
StateIcon StatusBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 176, 56, 0 }                          /* Zooming windows */
};
char far *OptZoomingWindowOff = (char far *)&ButtonImagePart9;  /* Opt zooming window off */
char far *OptZoomingWindowOn = (char far *)&ButtonImagePart10;  /* Opt zooming window on */
int OptZoomingWindowPos[2] = {  /* Opt zooming window position */
    -1,0};
char far *OptZoomingWindowCaption = (char far *)&OptTxtZoomingWindows;  /* Opt zooming window caption */
char OptZoomingWindowKey[6] = {0};  /* Opt zooming window key */
StateIcon ZoomBoxState = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 176, 76, 0 }                          /* Enable beeps */
};
char far *OptEnableBeepsOff = (char far *)&ButtonImagePart9;  /* Opt enable beeps off */
char far *OptEnableBeepsOn = (char far *)&ButtonImagePart10;  /* Opt enable beeps on */
int OptEnableBeepsPos[2] = {  /* Opt enable beeps position */
    -1,0};
char far *OptEnableBeepsCaption = (char far *)&OptTxtEnableBeeps;  /* Opt enable beeps caption */
char OptEnableBeepsKey[6] = {0};  /* Opt enable beeps key */
StateIcon BellBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 176, 96, 0 }                          /* VT102 emulation */
};
char far *OptVt102EmulatioOff = (char far *)&ButtonImagePart9;  /* Opt vt102 emulatio off */
char far *OptVt102EmulatioOn = (char far *)&ButtonImagePart10;  /* Opt vt102 emulatio on */
int OptVt102EmulatioPos[2] = {  /* Opt vt102 emulatio position */
    -1,0};
char far *OptVt102EmulatioCaption = (char far *)&OptTxtVt102Emulation;  /* Opt vt102 emulatio caption */
char OptVt102EmulatioKey[6] = {0};  /* Opt vt102 emulatio key */
StateIcon Vt102Box = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 176, 116, 0 }                         /* Shell via EMS or XMS */
};
char far *OptShellEmsXmsOff = (char far *)&ButtonImagePart9;  /* Opt shell EMS XMS off */
char far *OptShellEmsXmsOn = (char far *)&ButtonImagePart10;  /* Opt shell EMS XMS on */
int OptShellEmsXmsPos[2] = {  /* Opt shell EMS XMS position */
    -1,0};
char far *OptShellEmsXmsCaption = (char far *)&OptTxtShellEmsXms;  /* Opt shell EMS XMS caption */
char OptShellEmsXmsKey[6] = {0};  /* Opt shell EMS XMS key */
StateIcon SwapBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 176, 136, 0 }                         /* Mouse field select */
};
char far *OptMouseFieldSelOff = (char far *)&ButtonImagePart9;  /* Opt mouse field sel off */
char far *OptMouseFieldSelOn = (char far *)&ButtonImagePart10;  /* Opt mouse field sel on */
int OptMouseFieldSelPos[2] = {  /* Opt mouse field sel position */
    -1,0};
char far *OptMouseFieldSelCaption = (char far *)&OptTxtMouseFieldSelect;  /* Opt mouse field sel caption */
char OptMouseFieldSelKey[6] = {0};  /* Opt mouse field sel key */
StateIcon FieldSelectBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 400, 36, 0 }                          /* 101-key keyboard */
};
char far *Opt101KeyKeyboarOff = (char far *)&ButtonImagePart9;  /* Opt101 key keyboar off */
char far *Opt101KeyKeyboarOn = (char far *)&ButtonImagePart10;  /* Opt101 key keyboar on */
int Opt101KeyKeyboarPos[2] = {  /* Opt101 key keyboar position */
    -1,0};
char far *Opt101KeyKeyboarCaption = (char far *)&OptTxt101KeyKeyboard;  /* Opt101 key keyboar caption */
char Opt101KeyKeyboarKey[6] = {0};  /* Opt101 key keyboar key */
StateIcon KeyboardBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 400, 56, 0 }                          /* Hot key mode */
};
char far *OptHotKeyModeOff = (char far *)&ButtonImagePart9;  /* Opt hot key mode off */
char far *OptHotKeyModeOn = (char far *)&ButtonImagePart10;  /* Opt hot key mode on */
int OptHotKeyModePos[2] = {  /* Opt hot key mode position */
    -1,0};
char far *OptHotKeyModeCaption = (char far *)&OptTxtHotKeyMode;  /* Opt hot key mode caption */
char OptHotKeyModeKey[6] = {0};  /* Opt hot key mode key */
StateIcon HotKeysBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 400, 76, 0 }                          /* Data security */
};
char far *OptDataSecurityOff = (char far *)&ButtonImagePart9;  /* Opt data security off */
char far *OptDataSecurityOn = (char far *)&ButtonImagePart10;  /* Opt data security on */
int OptDataSecurityPos[2] = {  /* Opt data security position */
    -1,0};
char far *OptDataSecurityCaption = (char far *)&OptTxtDataSecurity;  /* Opt data security caption */
char OptDataSecurityKey[6] = {0};  /* Opt data security key */
StateIcon SecurityBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 400, 96, 0 }                          /* ZMODEM recovery */
};
char far *OptZmodemRecoverOff = (char far *)&ButtonImagePart9;  /* Opt ZMODEM recover off */
char far *OptZmodemRecoverOn = (char far *)&ButtonImagePart10;  /* Opt ZMODEM recover on */
int OptZmodemRecoverPos[2] = {  /* Opt ZMODEM recover position */
    -1,0};
char far *OptZmodemRecoverCaption = (char far *)&OptTxtZmodemRecovery;  /* Opt ZMODEM recover caption */
char OptZmodemRecoverKey[6] = {0};  /* Opt ZMODEM recover key */
StateIcon RecoveryBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 400, 116, 0 }                         /* Auto ZMODEM download */
};
char far *OptAutoZmodemDowOff = (char far *)&ButtonImagePart9;  /* Opt auto ZMODEM dow off */
char far *OptAutoZmodemDowOn = (char far *)&ButtonImagePart10;  /* Opt auto ZMODEM dow on */
int OptAutoZmodemDowPos[2] = {  /* Opt auto ZMODEM dow position */
    -1,0};
char far *OptAutoZmodemDowCaption = (char far *)&OptTxtAutoZmodemDownload;  /* Opt auto ZMODEM dow caption */
char OptAutoZmodemDowKey[6] = {0};  /* Opt auto ZMODEM dow key */
StateButton AutoZBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, PROMPT(449, 41)                         /* Scrollback size (K) */
};
char far *OptScrollbackSizeKPtr = (char far *)&OptTxtScrollbackSizeK;  /* Opt scrollback size k pointer */
LabelField OptCtrl4 = {  /* Opt ctrl 4 */
    TEXT_ONLY, FIELD(117, 189, 60)                  /* Download directory */
};
char far *OptDownloadPathPtr = (char far *)&DownloadPath;  /* Opt download path pointer */
StateField OptCtrl5 = {  /* Opt ctrl 5 */
    ENTRY(1, 566), FIELD(117, 217, 60)              /* Upload directory */
};
char far *OptUploadPathPtr = (char far *)&UploadPath;  /* Opt upload path pointer */
StateButton OptCtrl6 = {  /* Opt ctrl 6 */
    ENTRY(1, 567), PROMPT(15, 196)                  /* Download dir */
};
char far *OptDownloadDirPtr = (char far *)&OptTxtDownloadDir;  /* Opt download directory pointer */
LabelButton OptCtrl7 = {  /* Opt ctrl 7 */
    TEXT_ONLY, PROMPT(15, 224)                      /* Upload dir */
};
char far *OptUploadDirPtr = (char far *)&OptTxtUploadDir;  /* Opt upload directory pointer */
LabelButton OptCtrl8 = {  /* Opt ctrl 8 */
    TEXT_ONLY, PROMPT(449, 101)                     /* Printer (0 for none) */
};
char far *OptPrinterPort0NonePtr = (char far *)&OptTxtPrinterPort0None;  /* Opt printer port0 none pointer */
LabelField OptCtrl9 = {  /* Opt ctrl 9 */
    TEXT_ONLY, FIELD(500, 115, 1)                   /* Printer port */
};
char far *OptPrinterTextPtr = (char far *)&PrinterText;  /* Opt printer text pointer */
StateIcon OptTable = {  /* Opt table */
    ENTRY(1, 568), { 400, 136, 0 }                  /* Force DTR on exit */
};
char far *OptForceDtrOnExiOff = (char far *)&ButtonImagePart9;  /* Opt force DTR on exi off */
char far *OptForceDtrOnExiOn = (char far *)&ButtonImagePart10;  /* Opt force DTR on exi on */
int OptForceDtrOnExiPos[2] = {  /* Opt force DTR on exi position */
    -1,0};
char far *OptForceDtrOnExiCaption = (char far *)&OptTxtForceDtrOnExit;  /* Opt force DTR on exi caption */
char OptForceDtrOnExiKey[6] = {0};  /* Opt force DTR on exi key */
StateIcon ForceDtrBox = {  /* Shared by GetOptions and PutOptions */
    TOGGLE, { 176, 156, 0 }                         /* Alarm sounds */
};
char far *OptAlarmSoundsOff = (char far *)&ButtonImagePart9;  /* Opt alarm sounds off */
char far *OptAlarmSoundsOn = (char far *)&ButtonImagePart10;  /* Opt alarm sounds on */
int OptAlarmSoundsPos[2] = {  /* Opt alarm sounds position */
    -1,0};
char far *OptAlarmSoundsCaption = (char far *)&OptTxtAlarmSounds;  /* Opt alarm sounds caption */
char OptAlarmSoundsKey[6] = {0};  /* Opt alarm sounds key */
ButtonStateRec AlarmBox = TOGGLE;  /* Shared by GetOptions and PutOptions */
char OptTxtOk[9] = "  ~O~K  ";  /* Display text for ok */
char OptTxtCancel[9] = "CANCE~L~";  /* Display text for cancel */
char OptTxtSave[9] = " SA~V~E ";  /* Display text for save */
char OptTxtHelp[9] = " ~H~ELP ";  /* Display text for help */
char OptTxtStatusBar[23] = "          ~S~tatus Bar";  /* Display text for status bar */
char OptTxtZoomingWindows[23] = "     Zooming ~W~indows";  /* Display text for zooming windows */
char OptTxtEnableBeeps[23] = "        Enable ~B~eeps";  /* Display text for enable beeps */
char OptTxtVt102Emulation[23] = "    VT-102 ~E~mulation";  /* Display text for vt102 emulation */
char OptTxtShellEmsXms[23] = "    Shell to EMS/~X~MS";  /* Display text for shell EMS XMS */
char OptTxtMouseFieldSelect[23] = "  Mouse ~f~ield select";  /* Display text for mouse field select */
char OptTxt101KeyKeyboard[23] = "    101-key ~k~eyboard";  /* Display text for 101 key keyboard */
char OptTxtHotKeyMode[23] = "        Hot Key ~M~ode";  /* Display text for hot key mode */
char OptTxtDataSecurity[23] = "       D~a~ta Security";  /* Display text for data security */
char OptTxtZmodemRecovery[23] = "     Zmodem ~R~ecovery";  /* Display text for ZMODEM recovery */
char OptTxtAutoZmodemDownload[23] = "Auto ~Z~modem download";  /* Display text for auto ZMODEM download */
char OptTxtScrollbackSizeK[22] = "S~c~rollback Size (K)";  /* Display text for scrollback size k */
char OptTxtDownloadDir[15] = "~D~ownload Dir";  /* Display text for download directory */
char OptTxtUploadDir[15] = "  ~U~pload Dir";  /* Display text for upload directory */
char OptTxtPrinterPort0None[24] = "~P~rinter Port (0=none)";  /* Display text for printer port0 none */
char OptTxtForceDtrOnExit[20] = "Force D~T~R on exit";  /* Display text for force DTR on exit */
char OptTxtAlarmSounds[23] = "        Alarm Sou~n~ds";  /* Display text for alarm sounds */
char OptTxtBackslash[2] = "\\";  /* Display text for EndSlash */
char OptFmtLd[4] = "%ld";  /* Format template for GetOptions */
char OptTxt0[2] = "0";  /* Display text for GetOptions */
char OptFmtD[3] = "%d";  /* Format template for GetOptions */
char OptTxtModemSettingsDialo[22] = "Modem Settings Dialog";  /* Display text for EditOptions */
char OptTxtGeneralSettings[17] = "General Settings";  /* Display text for EditOptions */
char OptTxtValueSpecifiedOutR[34] = "Value specified is out of range!";  /* Display text for EditOptions */
