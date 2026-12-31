/* Modem dialing and hangup. */

#include "RIPTYPES.H"

int DialValue7;  /* Dial value 7 */
int DialValue8;  /* Shared by Dial and DialStatus */
int DialValue9;  /* Dial value 9 */
int DialValue10;  /* Shared by Dial and DialStatus */
int DialX;  /* Used by Dial and DialMessage */
int DialY;  /* Used by Dial and DialMessage */
int DialValue11;  /* Referenced by Dial */
int DialValue12;  /* Referenced by Dial */
char DialBuf[80];  /* Shared by Dial and DialStatus */
int DialValue13;  /* Shared by Dial and DialStatus */
int DialValue14;  /* Shared by Dial and DialStatus */
int DialValue15;  /* Referenced by Dial */
int DialValue16;  /* Dial value 16 */
int DialValue17;  /* Shared by Dial and DialStatus */
char far *DialStatusPtr;  /* Referenced by DialStatus */
int DialValue18;  /* Dial value 18 */
int DialValue19;  /* Referenced by Dial */
int DialValue20;  /* Dial value 20 */
int DialValue21;  /* Referenced by Dial */
int DialValue22;  /* Dial value 22 */
int DialValue23;  /* Referenced by Dial */
char far *DialPtr2;  /* Shared by Dial and DialStatus */
char DialCommandBuf[128];  /* Referenced by DialString */
extern char ButtonImagePart13[];  /* Button image part 13 */
extern char ButtonImagePart14[];  /* Button image part 14 */
extern char ButtonImagePart15[];  /* Button image part 15 */
extern char ButtonImagePart16[];  /* Button image part 16 */
extern char DialLabel1[8];  /* Dial label 1 */
extern char DialTxtCancel[9];  /* Display text for cancel */
extern char DialTxtDelete[9];  /* Display text for delete */
char ManualDialBuf[80] = {0};  /* Referenced by ManualDial */
int DialValue24 = 0;  /* Referenced by Dial */
ButtonHead DialCtrl = BUTTON(128, -40, 0);          /* Redial */
char far *DialLabel1Ptr = (char far *)&DialLabel1;  /* Dial label1 pointer */
ButtonStyle DialCtrl2 = LABEL(19, 1);  /* Dial ctrl 2 */
ButtonHead DialCancelRect = BUTTON(320, -40, 0);    /* Cancel */
char far *DialCancelPtr = (char far *)&DialTxtCancel;  /* Dial cancel pointer */
LabelIcon DialData = {  /* Dial data */
    LABEL(46, 0), { 464, 48, 0 }                    /* Up */
};
char far *DialButtonImagePart14Ptr = (char far *)&ButtonImagePart14;  /* Dial button image part14 pointer */
char far *DialButtonImagePart15Ptr = (char far *)&ButtonImagePart15;  /* Dial button image part15 pointer */
IconPair DialData2 = {  /* Dial data 2 */
    PICTURE(72), { 464, 58, 0 }                     /* Down */
};
char far *DialButtonImagePart13Ptr = (char far *)&ButtonImagePart13;  /* Dial button image part13 pointer */
char far *DialButtonImagePart16Ptr = (char far *)&ButtonImagePart16;  /* Dial button image part16 pointer */
IconStyle DialData3 = PICTURE(80);  /* Dial data 3 */
ButtonHead DialDeleteRect = BUTTON(314, -40, 0);    /* Delete */
char far *DialDeletePtr = (char far *)&DialTxtDelete;  /* Dial delete pointer */
ButtonStyle DialDeleteStyle = LABEL(32, 0);  /* Dial delete style */
char DialLabel1[8] = "~R~EDIAL";  /* Dial label 1 */
unsigned char DialStatusFlag = 0;  /* Referenced by DialStatus */
char DialTxtCancel[9] = "~C~ANCEL";  /* Display text for cancel */
char DialTxtDelete[9] = "~D~ELETE";  /* Display text for delete */
char DialTxt30[3] = "30";  /* Display text for DialDefaults */
char DialTxtDisconnecting[17] = "Disconnecting...";  /* Display text for HangUp */
char DialTxtText[4] = "+++";  /* Display text for HangUp */
char DialTxtHangupFailed[15] = "Hangup Failed!";  /* Display text for HangUp */
char DialTxtSystem[7] = "System";  /* Display text for DialLabels */
char DialTxtPhone[8] = "Phone #";  /* Display text for DialLabels */
char DialTxtAttempt[8] = "Attempt";  /* Display text for DialLabels */
char DialTxtStarted[8] = "Started";  /* Display text for DialLabels */
char DialTxtCurrent[8] = "Current";  /* Display text for DialLabels */
char DialTxtRemain[8] = "Remain.";  /* Display text for DialLabels */
char DialTxtMessage[8] = "Message";  /* Display text for DialLabels */
char DialFmtX[3] = "%X";  /* Format template for Dial */
char DialFmt03D[6] = "#%03d";  /* Format template for DialStatus */
char DialFmtD[3] = "%d";  /* Format template for Dial */
char DialFmtSSS[7] = "%s%s%s";  /* Format template for DialString */
char DialTxtSettingsDialog[16] = "Settings Dialog";  /* Display text for Dial */
char DialTxtM[3] = "^M";  /* Display text for Dial */
char DialTxtMaximumAttemptsRea[25] = "Maximum Attempts reached";  /* Display text for Dial */
char DialData4[15] = "Time elapsed.  ";  /* Referenced by Dial */
char DialTxtReDialing[14] = "Re-dialing...";  /* Display text for Dial */
char DialTxtConnected[11] = "Connected!";  /* Display text for Dial */
char DialTxtConnect[8] = "CONNECT";  /* Display text for Dial */
char DialTxtNoCarrier[11] = "NO CARRIER";  /* Display text for Dial */
char DialTxtNoConnectionReDial[30] = "No connection.  Re-dialing...";  /* Display text for Dial */
char DialTxtBusy[5] = "BUSY";  /* Display text for Dial */
char DialTxtSystemBusyReDialin[31] = "System is Busy.  Re-dialing...";  /* Display text for Dial */
char DialTxtVoice[6] = "VOICE";  /* Display text for Dial */
char DialTxtHumanVoiceDetected[37] = "Human Voice detected.  Next entry...";  /* Display text for Dial */
char DialTxtNoDialtone[12] = "NO DIALTONE";  /* Display text for Dial */
char DialTxtNoDialToneAborting[32] = "No Dial Tone.  Aborting dial...";  /* Display text for Dial */
char DialTxtDialAborted[13] = "Dial aborted";  /* Display text for Dial */
char DialTxtDeletedFromList[21] = "Deleted from list...";  /* Display text for Dial */
char DialTxtUseWhatDirectorySy[56] =  /* Display text for SystemDir */
    "Use what directory for System Files or <ENTER> for none";
char DialTxtDialWhatNumberTild[56] =  /* Display text for ManualDial */
    "Dial what number (tilde (~) = \253 second pause, F1=help)";
