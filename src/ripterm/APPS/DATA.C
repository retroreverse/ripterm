/* External application menu and editor. */

#include "RIPTYPES.H"

extern char ButtonImagePart11[];
extern char ButtonImagePart12[];
extern char AppTxtOk[9];
extern char AppTxtCancel[9];
extern char AppTxtHelp[9];
extern char AppTxtDescription[14];
extern char AppTxtCommandLine[15];
extern char AppTxtExtension[12];
extern char AppTxtNever[9];
extern char AppTxtAsk[9];
extern char AppTxtAlways[9];
extern char AppTxtPause[9];
extern char AppTxt123456789012345678[33];
extern char AppTxt234567890123456789[33];
extern char AppTxt345678901234567890[33];
extern char AppTxt456789012345678901[33];
extern char AppTxt567890123456789012[33];
extern char AppTxt678901234567890123[33];
extern char AppTxt789012345678901234[33];
extern char AppTxt890123456789012345[33];
extern char AppTxt901234567890123456[33];
extern char AppTxt012345678901234567[33];
extern char AppTxtExit[33];
extern char AppRecord[];
extern char AppCommand[];
extern char AppData[];
ButtonHead AppOkRect = BUTTON(110, -37, 0);         /* OK */
char far *AppOkPtr = (char far *)&AppTxtOk;
char AppBuf[6] = {0};
StateButton EditAppCtrl = {
    PUSH(24, 1), BUTTON(280, -37, 0)                /* Cancel */
};
char far *AppCancelPtr = (char far *)&AppTxtCancel;
LabelButton AppCtrl = {
    LABEL(46, 0), BUTTON(450, -37, 0)               /* Help */
};
char far *AppHelpPtr = (char far *)&AppTxtHelp;
LabelField AppCtrl2 = {
    LABEL(46, 0), FIELD(26, 44, 30)                 /* Description */
};
char far *AppAppRecordPtr = (char far *)&AppRecord;
StateButton AppCtrl3 = {
    ENTRY(1, 561), PROMPT(26, 32)                   /* Description */
};
char far *AppDescriptionPtr = (char far *)&AppTxtDescription;
LabelField AppCtrl4 = {
    TEXT_ONLY, FIELD(26, 90, 70)                    /* Command line */
};
char far *AppAppCommandPtr = (char far *)&AppCommand;
StateButton AppCtrl5 = {
    ENTRY(0, 560), PROMPT(26, 78)                   /* Command line */
};
char far *AppCommandLinePtr = (char far *)&AppTxtCommandLine;
LabelField AppCtrl6 = {
    TEXT_ONLY, FIELD(350, 44, 3)                    /* Extension */
};
char far *AppAppDataPtr = (char far *)&AppData;
StateButton AppCtrl7 = {
    ENTRY(0, 562), PROMPT(350, 32)                  /* Extension */
};
char far *AppExtensionPtr = (char far *)&AppTxtExtension;
LabelIcon AppData2 = {
    TEXT_ONLY, { 480, 31, 0 }                       /* Never */
};
char far *AppButtonImagePart11Ptr = (char far *)&ButtonImagePart11;
char far *AppButtonImagePart12Ptr = (char far *)&ButtonImagePart12;
int AppTable[2] = {
    -1,0};
char far *AppNeverPtr = (char far *)&AppTxtNever;
char AppBuf2[6] = {0};
StateIcon AppCtrl8 = {
    TOGGLE, { 480, 42, 0 }                          /* Ask */
};
char far *AppButtonImagePart11Ptr2 = (char far *)&ButtonImagePart11;
char far *AppButtonImagePart12Ptr2 = (char far *)&ButtonImagePart12;
int AppTable2[2] = {
    -1,0};
char far *AppAskPtr = (char far *)&AppTxtAsk;
char AppBuf3[6] = {0};
StateIcon AppCtrl9 = {
    TOGGLE, { 480, 53, 0 }                          /* Always */
};
char far *AppButtonImagePart11Ptr3 = (char far *)&ButtonImagePart11;
char far *AppButtonImagePart12Ptr3 = (char far *)&ButtonImagePart12;
int AppTable3[2] = {
    -1,0};
char far *AppAlwaysPtr = (char far *)&AppTxtAlways;
char AppBuf4[6] = {0};
StateIcon AppCtrl10 = {
    TOGGLE, { 480, 68, 0 }                          /* Pause */
};
char far *AppButtonImagePart11Ptr4 = (char far *)&ButtonImagePart11;
char far *AppButtonImagePart12Ptr4 = (char far *)&ButtonImagePart12;
int AppTable4[2] = {
    -1,0};
char far *AppPausePtr = (char far *)&AppTxtPause;
char AppBuf5[6] = {0};
ButtonStateRec AppData3 = TOGGLE;
char far *App123456789012345678Ptr = (char far *)&AppTxt123456789012345678;
char far *App234567890123456789Ptr = (char far *)&AppTxt234567890123456789;
char far *App345678901234567890Ptr = (char far *)&AppTxt345678901234567890;
char far *App456789012345678901Ptr = (char far *)&AppTxt456789012345678901;
char far *App567890123456789012Ptr = (char far *)&AppTxt567890123456789012;
char far *App678901234567890123Ptr = (char far *)&AppTxt678901234567890123;
char far *App789012345678901234Ptr = (char far *)&AppTxt789012345678901234;
char far *App890123456789012345Ptr = (char far *)&AppTxt890123456789012345;
char far *App901234567890123456Ptr = (char far *)&AppTxt901234567890123456;
char far *App012345678901234567Ptr = (char far *)&AppTxt012345678901234567;
char far *AppExitPtr = (char far *)&AppTxtExit;
char AppTxtOk[9] = "  O~K~  ";
char AppTxtCancel[9] = "CANCE~L~";
char AppTxtHelp[9] = " ~H~ELP ";
char AppTxtDescription[14] = "~D~escription";
char AppTxtCommandLine[15] = "~C~ommand Line";
char AppTxtExtension[12] = "~E~xtension";
char AppTxtNever[9] = " ~N~ever";
char AppTxtAsk[9] = "   ~A~sk";
char AppTxtAlways[9] = "Al~w~ays";
char AppTxtPause[9] = " ~P~AUSE";
char AppTxt123456789012345678[33] = "12345678901234567890123456789012";
char AppTxt234567890123456789[33] = "23456789012345678901234567890123";
char AppTxt345678901234567890[33] = "34567890123456789012345678901234";
char AppTxt456789012345678901[33] = "45678901234567890123456789012345";
char AppTxt567890123456789012[33] = "56789012345678901234567890123456";
char AppTxt678901234567890123[33] = "67890123456789012345678901234567";
char AppTxt789012345678901234[33] = "78901234567890123456789012345678";
char AppTxt890123456789012345[33] = "89012345678901234567890123456789";
char AppTxt901234567890123456[33] = "90123456789012345678901234567890";
char AppTxt012345678901234567[33] = "01234567890123456789012345678901";
char AppTxtExit[33] = "~E~xit                          ";
char AppTxtCantOpenApplicatio[28] = "Can't open application file";
char AppTxtApplicationExecuti[22] = "Application Execution";
char AppFmtCantReadApplicatio[32] = "Can't read application node #%d";
char AppFmtApplicationDCannot[35] = "Application #%d cannot be executed";
char AppFmtRunS[8] = "Run %s?";
char AppTxtRiptermApp[12] = "RIPTERM.APP";
char AppTxtCantCreateApplicat[42] =
    "Can't create application file RIPTERM.APP";
char AppFmtCantWriteBlankAppl[39] = "Can't write blank application node #%d";
char AppFmtApplicationD[16] = "Application #%d";
char AppTxtEditApplications[18] = "Edit Applications";
char AppFmtCantWriteApplicati[33] = "Can't write application node #%d";
char AppFmtApplicationDEditor[23] = "Application #%d Editor";
char AppTxtApplicationsDialog[21] = "Applications Dialog";
