/* External application menu and editor. */

#include "RIPTYPES.H"

extern char ButtonImagePart11[];  /* Button image part 11 */
extern char ButtonImagePart12[];  /* Button image part 12 */
extern char AppTxtOk[9];  /* Display text for ok */
extern char AppTxtCancel[9];  /* Display text for cancel */
extern char AppTxtHelp[9];  /* Display text for help */
extern char AppTxtDescription[14];  /* Display text for description */
extern char AppTxtCommandLine[15];  /* Display text for command line */
extern char AppTxtExtension[12];  /* Display text for extension */
extern char AppTxtNever[9];  /* Display text for never */
extern char AppTxtAsk[9];  /* Display text for ask */
extern char AppTxtAlways[9];  /* Display text for always */
extern char AppTxtPause[9];  /* Display text for pause */
extern char AppTxt123456789012345678[33];  /* Display text for 123456789012345678 */
extern char AppTxt234567890123456789[33];  /* Display text for 234567890123456789 */
extern char AppTxt345678901234567890[33];  /* Display text for 345678901234567890 */
extern char AppTxt456789012345678901[33];  /* Display text for 456789012345678901 */
extern char AppTxt567890123456789012[33];  /* Display text for 567890123456789012 */
extern char AppTxt678901234567890123[33];  /* Display text for 678901234567890123 */
extern char AppTxt789012345678901234[33];  /* Display text for 789012345678901234 */
extern char AppTxt890123456789012345[33];  /* Display text for 890123456789012345 */
extern char AppTxt901234567890123456[33];  /* Display text for 901234567890123456 */
extern char AppTxt012345678901234567[33];  /* Display text for 012345678901234567 */
extern char AppTxtExit[33];  /* Display text for exit */
extern char AppRecord[];  /* App record shared across routines */
extern char AppCommand[];  /* App command shared across routines */
extern char AppData[];  /* Shared by EditApps and InitTerminal */
ButtonHead AppOkRect = BUTTON(110, -37, 0);         /* OK */
char far *AppOkPtr = (char far *)&AppTxtOk;  /* App ok pointer */
char AppBuf[6] = {0};  /* App buffer */
StateButton EditAppCtrl = {  /* Referenced by EditApp */
    PUSH(24, 1), BUTTON(280, -37, 0)                /* Cancel */
};
char far *AppCancelPtr = (char far *)&AppTxtCancel;  /* App cancel pointer */
LabelButton AppCtrl = {  /* App ctrl */
    LABEL(46, 0), BUTTON(450, -37, 0)               /* Help */
};
char far *AppHelpPtr = (char far *)&AppTxtHelp;  /* App help pointer */
LabelField AppCtrl2 = {  /* App ctrl 2 */
    LABEL(46, 0), FIELD(26, 44, 30)                 /* Description */
};
char far *AppAppRecordPtr = (char far *)&AppRecord;  /* App app record pointer */
StateButton AppCtrl3 = {  /* App ctrl 3 */
    ENTRY(1, 561), PROMPT(26, 32)                   /* Description */
};
char far *AppDescriptionPtr = (char far *)&AppTxtDescription;  /* App description pointer */
LabelField AppCtrl4 = {  /* App ctrl 4 */
    TEXT_ONLY, FIELD(26, 90, 70)                    /* Command line */
};
char far *AppAppCommandPtr = (char far *)&AppCommand;  /* App app command pointer */
StateButton AppCtrl5 = {  /* App ctrl 5 */
    ENTRY(0, 560), PROMPT(26, 78)                   /* Command line */
};
char far *AppCommandLinePtr = (char far *)&AppTxtCommandLine;  /* App command line pointer */
LabelField AppCtrl6 = {  /* App ctrl 6 */
    TEXT_ONLY, FIELD(350, 44, 3)                    /* Extension */
};
char far *AppAppDataPtr = (char far *)&AppData;  /* App app data pointer */
StateButton AppCtrl7 = {  /* App ctrl 7 */
    ENTRY(0, 562), PROMPT(350, 32)                  /* Extension */
};
char far *AppExtensionPtr = (char far *)&AppTxtExtension;  /* App extension pointer */
LabelIcon AppData2 = {  /* App data 2 */
    TEXT_ONLY, { 480, 31, 0 }                       /* Never */
};
char far *AppButtonImagePart11Ptr = (char far *)&ButtonImagePart11;  /* App button image part11 pointer */
char far *AppButtonImagePart12Ptr = (char far *)&ButtonImagePart12;  /* App button image part12 pointer */
int AppTable[2] = {  /* App table */
    -1,0};
char far *AppNeverPtr = (char far *)&AppTxtNever;  /* App never pointer */
char AppBuf2[6] = {0};  /* App buffer 2 */
StateIcon AppCtrl8 = {  /* Used by EditApp and InitAppButtons */
    TOGGLE, { 480, 42, 0 }                          /* Ask */
};
char far *AppButtonImagePart11Ptr2 = (char far *)&ButtonImagePart11;  /* App button image part11 pointer 2 */
char far *AppButtonImagePart12Ptr2 = (char far *)&ButtonImagePart12;  /* App button image part12 pointer 2 */
int AppTable2[2] = {  /* App table 2 */
    -1,0};
char far *AppAskPtr = (char far *)&AppTxtAsk;  /* App ask pointer */
char AppBuf3[6] = {0};  /* App buffer 3 */
StateIcon AppCtrl9 = {  /* Used by EditApp and InitAppButtons */
    TOGGLE, { 480, 53, 0 }                          /* Always */
};
char far *AppButtonImagePart11Ptr3 = (char far *)&ButtonImagePart11;  /* App button image part11 pointer 3 */
char far *AppButtonImagePart12Ptr3 = (char far *)&ButtonImagePart12;  /* App button image part12 pointer 3 */
int AppTable3[2] = {  /* App table 3 */
    -1,0};
char far *AppAlwaysPtr = (char far *)&AppTxtAlways;  /* App always pointer */
char AppBuf4[6] = {0};  /* App buffer 4 */
StateIcon AppCtrl10 = {  /* Used by EditApp and InitAppButtons */
    TOGGLE, { 480, 68, 0 }                          /* Pause */
};
char far *AppButtonImagePart11Ptr4 = (char far *)&ButtonImagePart11;  /* App button image part11 pointer 4 */
char far *AppButtonImagePart12Ptr4 = (char far *)&ButtonImagePart12;  /* App button image part12 pointer 4 */
int AppTable4[2] = {  /* App table 4 */
    -1,0};
char far *AppPausePtr = (char far *)&AppTxtPause;  /* App pause pointer */
char AppBuf5[6] = {0};  /* App buffer 5 */
ButtonStateRec AppData3 = TOGGLE;  /* Shared by InitAppButtons and ReadAppButtons */
char far *App123456789012345678Ptr = (char far *)&AppTxt123456789012345678;  /* Used by EditApps and ListApps */
char far *App234567890123456789Ptr = (char far *)&AppTxt234567890123456789;  /* App234567890123456789 pointer */
char far *App345678901234567890Ptr = (char far *)&AppTxt345678901234567890;  /* App345678901234567890 pointer */
char far *App456789012345678901Ptr = (char far *)&AppTxt456789012345678901;  /* App456789012345678901 pointer */
char far *App567890123456789012Ptr = (char far *)&AppTxt567890123456789012;  /* App567890123456789012 pointer */
char far *App678901234567890123Ptr = (char far *)&AppTxt678901234567890123;  /* App678901234567890123 pointer */
char far *App789012345678901234Ptr = (char far *)&AppTxt789012345678901234;  /* App789012345678901234 pointer */
char far *App890123456789012345Ptr = (char far *)&AppTxt890123456789012345;  /* App890123456789012345 pointer */
char far *App901234567890123456Ptr = (char far *)&AppTxt901234567890123456;  /* App901234567890123456 pointer */
char far *App012345678901234567Ptr = (char far *)&AppTxt012345678901234567;  /* App012345678901234567 pointer */
char far *AppExitPtr = (char far *)&AppTxtExit;  /* App exit pointer */
char AppTxtOk[9] = "  O~K~  ";  /* Display text for ok */
char AppTxtCancel[9] = "CANCE~L~";  /* Display text for cancel */
char AppTxtHelp[9] = " ~H~ELP ";  /* Display text for help */
char AppTxtDescription[14] = "~D~escription";  /* Display text for description */
char AppTxtCommandLine[15] = "~C~ommand Line";  /* Display text for command line */
char AppTxtExtension[12] = "~E~xtension";  /* Display text for extension */
char AppTxtNever[9] = " ~N~ever";  /* Display text for never */
char AppTxtAsk[9] = "   ~A~sk";  /* Display text for ask */
char AppTxtAlways[9] = "Al~w~ays";  /* Display text for always */
char AppTxtPause[9] = " ~P~AUSE";  /* Display text for pause */
char AppTxt123456789012345678[33] = "12345678901234567890123456789012";  /* Display text for 123456789012345678 */
char AppTxt234567890123456789[33] = "23456789012345678901234567890123";  /* Display text for 234567890123456789 */
char AppTxt345678901234567890[33] = "34567890123456789012345678901234";  /* Display text for 345678901234567890 */
char AppTxt456789012345678901[33] = "45678901234567890123456789012345";  /* Display text for 456789012345678901 */
char AppTxt567890123456789012[33] = "56789012345678901234567890123456";  /* Display text for 567890123456789012 */
char AppTxt678901234567890123[33] = "67890123456789012345678901234567";  /* Display text for 678901234567890123 */
char AppTxt789012345678901234[33] = "78901234567890123456789012345678";  /* Display text for 789012345678901234 */
char AppTxt890123456789012345[33] = "89012345678901234567890123456789";  /* Display text for 890123456789012345 */
char AppTxt901234567890123456[33] = "90123456789012345678901234567890";  /* Display text for 901234567890123456 */
char AppTxt012345678901234567[33] = "01234567890123456789012345678901";  /* Display text for 012345678901234567 */
char AppTxtExit[33] = "~E~xit                          ";  /* Display text for exit */
char AppTxtCantOpenApplicatio[28] = "Can't open application file";  /* Display text for EditApps */
char AppTxtApplicationExecuti[22] = "Application Execution";  /* Display text for RunAppMenu */
char AppFmtCantReadApplicatio[32] = "Can't read application node #%d";  /* Format template for EditApps */
char AppFmtApplicationDCannot[35] = "Application #%d cannot be executed";  /* Format template for RunApp */
char AppFmtRunS[8] = "Run %s?";  /* Format template for RunApp */
char AppTxtRiptermApp[12] = "RIPTERM.APP";  /* Display text for CreateApps */
char AppTxtCantCreateApplicat[42] =  /* Display text for CreateApps */
    "Can't create application file RIPTERM.APP";
char AppFmtCantWriteBlankAppl[39] = "Can't write blank application node #%d";  /* Format template for CreateApps */
char AppFmtApplicationD[16] = "Application #%d";  /* Format template for ListApps */
char AppTxtEditApplications[18] = "Edit Applications";  /* Display text for EditApps */
char AppFmtCantWriteApplicati[33] = "Can't write application node #%d";  /* Format template for EditApps */
char AppFmtApplicationDEditor[23] = "Application #%d Editor";  /* Format template for EditApp */
char AppTxtApplicationsDialog[21] = "Applications Dialog";  /* Display text for EditApp */
