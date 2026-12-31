/* Modem dialing and hangup. */

#include "RIPTYPES.H"

int DialValue7;
int DialValue8;
int DialValue9;
int DialValue10;
int DialX;
int DialY;
int DialValue11;
int DialValue12;
char DialBuf[80];
int DialValue13;
int DialValue14;
int DialValue15;
int DialValue16;
int DialValue17;
char far *DialStatusPtr;
int DialValue18;
int DialValue19;
int DialValue20;
int DialValue21;
int DialValue22;
int DialValue23;
char far *DialPtr2;
char DialCommandBuf[128];
extern char ButtonImagePart13[];
extern char ButtonImagePart14[];
extern char ButtonImagePart15[];
extern char ButtonImagePart16[];
extern char DialLabel1[8];
extern char DialTxtCancel[9];
extern char DialTxtDelete[9];
char ManualDialBuf[80] = {0};
int DialValue24 = 0;
ButtonHead DialCtrl = BUTTON(128, -40, 0);          /* Redial */
char far *DialLabel1Ptr = (char far *)&DialLabel1;
ButtonStyle DialCtrl2 = LABEL(19, 1);
ButtonHead DialCancelRect = BUTTON(320, -40, 0);    /* Cancel */
char far *DialCancelPtr = (char far *)&DialTxtCancel;
LabelIcon DialData = {
    LABEL(46, 0), { 464, 48, 0 }                    /* Up */
};
char far *DialButtonImagePart14Ptr = (char far *)&ButtonImagePart14;
char far *DialButtonImagePart15Ptr = (char far *)&ButtonImagePart15;
IconPair DialData2 = {
    PICTURE(72), { 464, 58, 0 }                     /* Down */
};
char far *DialButtonImagePart13Ptr = (char far *)&ButtonImagePart13;
char far *DialButtonImagePart16Ptr = (char far *)&ButtonImagePart16;
IconStyle DialData3 = PICTURE(80);
ButtonHead DialDeleteRect = BUTTON(314, -40, 0);    /* Delete */
char far *DialDeletePtr = (char far *)&DialTxtDelete;
ButtonStyle DialDeleteStyle = LABEL(32, 0);
char DialLabel1[8] = "~R~EDIAL";
unsigned char DialStatusFlag = 0;
char DialTxtCancel[9] = "~C~ANCEL";
char DialTxtDelete[9] = "~D~ELETE";
char DialTxt30[3] = "30";
char DialTxtDisconnecting[17] = "Disconnecting...";
char DialTxtText[4] = "+++";
char DialTxtHangupFailed[15] = "Hangup Failed!";
char DialTxtSystem[7] = "System";
char DialTxtPhone[8] = "Phone #";
char DialTxtAttempt[8] = "Attempt";
char DialTxtStarted[8] = "Started";
char DialTxtCurrent[8] = "Current";
char DialTxtRemain[8] = "Remain.";
char DialTxtMessage[8] = "Message";
char DialFmtX[3] = "%X";
char DialFmt03D[6] = "#%03d";
char DialFmtD[3] = "%d";
char DialFmtSSS[7] = "%s%s%s";
char DialTxtSettingsDialog[16] = "Settings Dialog";
char DialTxtM[3] = "^M";
char DialTxtMaximumAttemptsRea[25] = "Maximum Attempts reached";
char DialData4[15] = "Time elapsed.  ";
char DialTxtReDialing[14] = "Re-dialing...";
char DialTxtConnected[11] = "Connected!";
char DialTxtConnect[8] = "CONNECT";
char DialTxtNoCarrier[11] = "NO CARRIER";
char DialTxtNoConnectionReDial[30] = "No connection.  Re-dialing...";
char DialTxtBusy[5] = "BUSY";
char DialTxtSystemBusyReDialin[31] = "System is Busy.  Re-dialing...";
char DialTxtVoice[6] = "VOICE";
char DialTxtHumanVoiceDetected[37] = "Human Voice detected.  Next entry...";
char DialTxtNoDialtone[12] = "NO DIALTONE";
char DialTxtNoDialToneAborting[32] = "No Dial Tone.  Aborting dial...";
char DialTxtDialAborted[13] = "Dial aborted";
char DialTxtDeletedFromList[21] = "Deleted from list...";
char DialTxtUseWhatDirectorySy[56] =
    "Use what directory for System Files or <ENTER> for none";
char DialTxtDialWhatNumberTild[56] =
    "Dial what number (tilde (~) = \253 second pause, F1=help)";
