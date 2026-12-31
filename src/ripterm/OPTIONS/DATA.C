/* General setup dialog. */

#include "RIPTYPES.H"

char HistoryTextSize[6];
int PrinterText;
char UploadPath[61];
char DownloadPath[61];
extern char ButtonImagePart9[];
extern char ButtonImagePart10[];
extern char OptTxtOk[9];
extern char OptTxtCancel[9];
extern char OptTxtSave[9];
extern char OptTxtHelp[9];
extern char OptTxtStatusBar[23];
extern char OptTxtZoomingWindows[23];
extern char OptTxtEnableBeeps[23];
extern char OptTxtVt102Emulation[23];
extern char OptTxtShellEmsXms[23];
extern char OptTxtMouseFieldSelect[23];
extern char OptTxt101KeyKeyboard[23];
extern char OptTxtHotKeyMode[23];
extern char OptTxtDataSecurity[23];
extern char OptTxtZmodemRecovery[23];
extern char OptTxtAutoZmodemDownload[23];
extern char OptTxtScrollbackSizeK[22];
extern char OptTxtDownloadDir[15];
extern char OptTxtUploadDir[15];
extern char OptTxtPrinterPort0None[24];
extern char OptTxtForceDtrOnExit[20];
extern char OptTxtAlarmSounds[23];
ButtonHead OptOkRect = BUTTON(90, -37, 0);          /* OK */
char far *OptOkPtr = (char far *)&OptTxtOk;
char OptBuf[6] = {0};
StateButton GetOptionsCtrl = {
    PUSH(0, 1), BUTTON(215, -37, 0)                 /* Cancel */
};
char far *OptCancelPtr = (char far *)&OptTxtCancel;
LabelButton OptCtrl = {
    LABEL(0, 0), BUTTON(340, -37, 0)                /* Save */
};
char far *OptSavePtr = (char far *)&OptTxtSave;
LabelButton OptCtrl2 = {
    LABEL(0, 0), BUTTON(465, -37, 0)                /* Help */
};
char far *OptHelpPtr = (char far *)&OptTxtHelp;
LabelField OptCtrl3 = {
    LABEL(0, 0), FIELD(500, 55, 3)                  /* History size */
};
char far *OptHistoryTextSizePtr = (char far *)&HistoryTextSize;
StateIcon OptHistoryTextSizeStyle = {
    ENTRY(1, 217), { 176, 36, 0 }                   /* Status bar */
};
char far *OptStatusBarOff = (char far *)&ButtonImagePart9;
char far *OptStatusBarOn = (char far *)&ButtonImagePart10;
int OptStatusBarPos[2] = {
    -1,0};
char far *OptStatusBarCaption = (char far *)&OptTxtStatusBar;
char OptStatusBarKey[6] = {0};
StateIcon StatusBox = {
    TOGGLE, { 176, 56, 0 }                          /* Zooming windows */
};
char far *OptZoomingWindowOff = (char far *)&ButtonImagePart9;
char far *OptZoomingWindowOn = (char far *)&ButtonImagePart10;
int OptZoomingWindowPos[2] = {
    -1,0};
char far *OptZoomingWindowCaption = (char far *)&OptTxtZoomingWindows;
char OptZoomingWindowKey[6] = {0};
StateIcon ZoomBoxState = {
    TOGGLE, { 176, 76, 0 }                          /* Enable beeps */
};
char far *OptEnableBeepsOff = (char far *)&ButtonImagePart9;
char far *OptEnableBeepsOn = (char far *)&ButtonImagePart10;
int OptEnableBeepsPos[2] = {
    -1,0};
char far *OptEnableBeepsCaption = (char far *)&OptTxtEnableBeeps;
char OptEnableBeepsKey[6] = {0};
StateIcon BellBox = {
    TOGGLE, { 176, 96, 0 }                          /* VT102 emulation */
};
char far *OptVt102EmulatioOff = (char far *)&ButtonImagePart9;
char far *OptVt102EmulatioOn = (char far *)&ButtonImagePart10;
int OptVt102EmulatioPos[2] = {
    -1,0};
char far *OptVt102EmulatioCaption = (char far *)&OptTxtVt102Emulation;
char OptVt102EmulatioKey[6] = {0};
StateIcon Vt102Box = {
    TOGGLE, { 176, 116, 0 }                         /* Shell via EMS or XMS */
};
char far *OptShellEmsXmsOff = (char far *)&ButtonImagePart9;
char far *OptShellEmsXmsOn = (char far *)&ButtonImagePart10;
int OptShellEmsXmsPos[2] = {
    -1,0};
char far *OptShellEmsXmsCaption = (char far *)&OptTxtShellEmsXms;
char OptShellEmsXmsKey[6] = {0};
StateIcon SwapBox = {
    TOGGLE, { 176, 136, 0 }                         /* Mouse field select */
};
char far *OptMouseFieldSelOff = (char far *)&ButtonImagePart9;
char far *OptMouseFieldSelOn = (char far *)&ButtonImagePart10;
int OptMouseFieldSelPos[2] = {
    -1,0};
char far *OptMouseFieldSelCaption = (char far *)&OptTxtMouseFieldSelect;
char OptMouseFieldSelKey[6] = {0};
StateIcon FieldSelectBox = {
    TOGGLE, { 400, 36, 0 }                          /* 101-key keyboard */
};
char far *Opt101KeyKeyboarOff = (char far *)&ButtonImagePart9;
char far *Opt101KeyKeyboarOn = (char far *)&ButtonImagePart10;
int Opt101KeyKeyboarPos[2] = {
    -1,0};
char far *Opt101KeyKeyboarCaption = (char far *)&OptTxt101KeyKeyboard;
char Opt101KeyKeyboarKey[6] = {0};
StateIcon KeyboardBox = {
    TOGGLE, { 400, 56, 0 }                          /* Hot key mode */
};
char far *OptHotKeyModeOff = (char far *)&ButtonImagePart9;
char far *OptHotKeyModeOn = (char far *)&ButtonImagePart10;
int OptHotKeyModePos[2] = {
    -1,0};
char far *OptHotKeyModeCaption = (char far *)&OptTxtHotKeyMode;
char OptHotKeyModeKey[6] = {0};
StateIcon HotKeysBox = {
    TOGGLE, { 400, 76, 0 }                          /* Data security */
};
char far *OptDataSecurityOff = (char far *)&ButtonImagePart9;
char far *OptDataSecurityOn = (char far *)&ButtonImagePart10;
int OptDataSecurityPos[2] = {
    -1,0};
char far *OptDataSecurityCaption = (char far *)&OptTxtDataSecurity;
char OptDataSecurityKey[6] = {0};
StateIcon SecurityBox = {
    TOGGLE, { 400, 96, 0 }                          /* ZMODEM recovery */
};
char far *OptZmodemRecoverOff = (char far *)&ButtonImagePart9;
char far *OptZmodemRecoverOn = (char far *)&ButtonImagePart10;
int OptZmodemRecoverPos[2] = {
    -1,0};
char far *OptZmodemRecoverCaption = (char far *)&OptTxtZmodemRecovery;
char OptZmodemRecoverKey[6] = {0};
StateIcon RecoveryBox = {
    TOGGLE, { 400, 116, 0 }                         /* Auto ZMODEM download */
};
char far *OptAutoZmodemDowOff = (char far *)&ButtonImagePart9;
char far *OptAutoZmodemDowOn = (char far *)&ButtonImagePart10;
int OptAutoZmodemDowPos[2] = {
    -1,0};
char far *OptAutoZmodemDowCaption = (char far *)&OptTxtAutoZmodemDownload;
char OptAutoZmodemDowKey[6] = {0};
StateButton AutoZBox = {
    TOGGLE, PROMPT(449, 41)                         /* Scrollback size (K) */
};
char far *OptScrollbackSizeKPtr = (char far *)&OptTxtScrollbackSizeK;
LabelField OptCtrl4 = {
    TEXT_ONLY, FIELD(117, 189, 60)                  /* Download directory */
};
char far *OptDownloadPathPtr = (char far *)&DownloadPath;
StateField OptCtrl5 = {
    ENTRY(1, 566), FIELD(117, 217, 60)              /* Upload directory */
};
char far *OptUploadPathPtr = (char far *)&UploadPath;
StateButton OptCtrl6 = {
    ENTRY(1, 567), PROMPT(15, 196)                  /* Download dir */
};
char far *OptDownloadDirPtr = (char far *)&OptTxtDownloadDir;
LabelButton OptCtrl7 = {
    TEXT_ONLY, PROMPT(15, 224)                      /* Upload dir */
};
char far *OptUploadDirPtr = (char far *)&OptTxtUploadDir;
LabelButton OptCtrl8 = {
    TEXT_ONLY, PROMPT(449, 101)                     /* Printer (0 for none) */
};
char far *OptPrinterPort0NonePtr = (char far *)&OptTxtPrinterPort0None;
LabelField OptCtrl9 = {
    TEXT_ONLY, FIELD(500, 115, 1)                   /* Printer port */
};
char far *OptPrinterTextPtr = (char far *)&PrinterText;
StateIcon OptTable = {
    ENTRY(1, 568), { 400, 136, 0 }                  /* Force DTR on exit */
};
char far *OptForceDtrOnExiOff = (char far *)&ButtonImagePart9;
char far *OptForceDtrOnExiOn = (char far *)&ButtonImagePart10;
int OptForceDtrOnExiPos[2] = {
    -1,0};
char far *OptForceDtrOnExiCaption = (char far *)&OptTxtForceDtrOnExit;
char OptForceDtrOnExiKey[6] = {0};
StateIcon ForceDtrBox = {
    TOGGLE, { 176, 156, 0 }                         /* Alarm sounds */
};
char far *OptAlarmSoundsOff = (char far *)&ButtonImagePart9;
char far *OptAlarmSoundsOn = (char far *)&ButtonImagePart10;
int OptAlarmSoundsPos[2] = {
    -1,0};
char far *OptAlarmSoundsCaption = (char far *)&OptTxtAlarmSounds;
char OptAlarmSoundsKey[6] = {0};
ButtonStateRec AlarmBox = TOGGLE;
char OptTxtOk[9] = "  ~O~K  ";
char OptTxtCancel[9] = "CANCE~L~";
char OptTxtSave[9] = " SA~V~E ";
char OptTxtHelp[9] = " ~H~ELP ";
char OptTxtStatusBar[23] = "          ~S~tatus Bar";
char OptTxtZoomingWindows[23] = "     Zooming ~W~indows";
char OptTxtEnableBeeps[23] = "        Enable ~B~eeps";
char OptTxtVt102Emulation[23] = "    VT-102 ~E~mulation";
char OptTxtShellEmsXms[23] = "    Shell to EMS/~X~MS";
char OptTxtMouseFieldSelect[23] = "  Mouse ~f~ield select";
char OptTxt101KeyKeyboard[23] = "    101-key ~k~eyboard";
char OptTxtHotKeyMode[23] = "        Hot Key ~M~ode";
char OptTxtDataSecurity[23] = "       D~a~ta Security";
char OptTxtZmodemRecovery[23] = "     Zmodem ~R~ecovery";
char OptTxtAutoZmodemDownload[23] = "Auto ~Z~modem download";
char OptTxtScrollbackSizeK[22] = "S~c~rollback Size (K)";
char OptTxtDownloadDir[15] = "~D~ownload Dir";
char OptTxtUploadDir[15] = "  ~U~pload Dir";
char OptTxtPrinterPort0None[24] = "~P~rinter Port (0=none)";
char OptTxtForceDtrOnExit[20] = "Force D~T~R on exit";
char OptTxtAlarmSounds[23] = "        Alarm Sou~n~ds";
char OptTxtBackslash[2] = "\\";
char OptFmtLd[4] = "%ld";
char OptTxt0[2] = "0";
char OptFmtD[3] = "%d";
char OptTxtModemSettingsDialo[22] = "Modem Settings Dialog";
char OptTxtGeneralSettings[17] = "General Settings";
char OptTxtValueSpecifiedOutR[34] = "Value specified is out of range!";
