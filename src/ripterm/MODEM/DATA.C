/* Modem setup dialog. */

#include "RIPTYPES.H"

extern char ButtonImagePart9[];
extern char ButtonImagePart10[];
extern char ModemInit[];
extern char ModemAnswer[];
extern char ResetString[];
extern char DialTime[];
extern char ModemLabel1[8];
extern unsigned char ModemLabel2;
extern char ModemTxtCancel[9];
extern char ModemTxtSave[9];
extern char ModemTxtHelp[9];
extern char ModemTxtModemInit[14];
extern char ModemTxtAutoAnswer[14];
extern char ModemTxtModemReset[14];
extern char ModemTxtRedialTime[14];
extern char ModemLabel10[10];
extern char ModemLabel11[10];
extern char ModemLabel12[10];
extern char ModemLabel13[10];
extern char ModemTxtComPort[14];
extern char ModemTxtBaudRate[14];
extern char ModemTxtDataBits[14];
extern char ModemTxtParity[14];
extern char ModemTxtStopBits[14];
extern char ModemTxtUseModem[12];
extern char ModemTxtAddCrLf[12];
extern char ModemTxtRtsCts[10];
extern char ModemTxtPortLock[12];
extern char ModemTxtLocalEcho[13];
extern char ModemTxtDtrHangup[13];
ButtonHead EditModemCtrl = BUTTON(25, -37, 0);      /* OK */
char far *ModemLabel1Ptr = (char far *)&ModemLabel1;
char ModemBuf[6] = {0};
StateButton GetModemCtrl = {
    PUSH(24, 1), BUTTON(100, -37, 0)                /* Cancel */
};
char far *ModemCancelPtr = (char far *)&ModemTxtCancel;
LabelButton ModemCtrl = {
    LABEL(46, 0), BUTTON(175, -37, 0)               /* Save */
};
char far *ModemSavePtr = (char far *)&ModemTxtSave;
LabelButton ModemCtrl2 = {
    LABEL(46, 0), BUTTON(250, -37, 0)               /* Help */
};
char far *ModemHelpPtr = (char far *)&ModemTxtHelp;
LabelButton ModemCtrl3 = {
    LABEL(46, 0), PROMPT(251, 10)
};
char far *ModemLabel2Ptr = (char far *)&ModemLabel2;
LabelField ModemCtrl4 = {
    TEXT_ONLY, FIELD(125, 32, 44)                   /* Modem init */
};
char far *ModemModemInitPtr = (char far *)&ModemInit;
StateField ModemCtrl5 = {
    ENTRY(1, 302), FIELD(125, 63, 44)               /* Auto answer */
};
char far *ModemModemAnswerPtr = (char far *)&ModemAnswer;
StateField ModemCtrl6 = {
    ENTRY(0, 303), FIELD(125, 94, 44)               /* Modem reset */
};
char far *ModemResetStringPtr = (char far *)&ResetString;
StateField ModemCtrl7 = {
    ENTRY(0, 304), FIELD(125, 124, 3)               /* Redial time */
};
char far *ModemDialTimePtr = (char far *)&DialTime;
StateButton ModemCtrl8 = {
    ENTRY(0, 355), PROMPT(30, 39)                   /* Modem init */
};
char far *ModemModemInitPtr2 = (char far *)&ModemTxtModemInit;
LabelButton ModemCtrl9 = {
    TEXT_ONLY, PROMPT(30, 70)                       /* Auto answer */
};
char far *ModemAutoAnswerPtr = (char far *)&ModemTxtAutoAnswer;
LabelButton ModemCtrl10 = {
    TEXT_ONLY, PROMPT(30, 100)                      /* Modem reset */
};
char far *ModemModemResetPtr = (char far *)&ModemTxtModemReset;
LabelButton ModemCtrl11 = {
    TEXT_ONLY, PROMPT(30, 130)                      /* Redial time */
};
char far *ModemRedialTimePtr = (char far *)&ModemTxtRedialTime;
LabelButton ModemCtrl12 = {
    TEXT_ONLY, BUTTON(409, 125, 0)                  /* COM port */
};
char far *ModemLabel10Ptr = (char far *)&ModemLabel10;
LabelButton ModemCtrl13 = {
    LABEL(46, 0), BUTTON(409, 151, 0)               /* Baud rate */
};
char far *ModemLabel11Ptr = (char far *)&ModemLabel11;
LabelButton ModemCtrl14 = {
    LABEL(46, 0), BUTTON(409, 177, 0)               /* Data bits */
};
char far *ModemLabel12Ptr = (char far *)&ModemLabel12;
LabelButton ModemCtrl15 = {
    LABEL(46, 0), BUTTON(409, 203, 0)               /* Parity */
};
char far *ModemLabel13Ptr = (char far *)&ModemLabel13;
LabelButton ModemCtrl16 = {
    LABEL(46, 0), BUTTON(409, 229, 0)               /* Stop bits */
};
char far *ModemLabel10Ptr2 = (char far *)&ModemLabel10;
LabelButton ModemCtrl17 = {
    LABEL(46, 0), PROMPT(313, 132)                  /* COM port */
};
char far *ModemComPortPtr = (char far *)&ModemTxtComPort;
LabelButton ModemCtrl18 = {
    TEXT_ONLY, PROMPT(313, 158)                     /* Baud rate */
};
char far *ModemBaudRatePtr = (char far *)&ModemTxtBaudRate;
LabelButton ModemCtrl19 = {
    TEXT_ONLY, PROMPT(313, 184)                     /* Data bits */
};
char far *ModemDataBitsPtr = (char far *)&ModemTxtDataBits;
LabelButton ModemCtrl20 = {
    TEXT_ONLY, PROMPT(313, 210)                     /* Parity */
};
char far *ModemParityPtr = (char far *)&ModemTxtParity;
LabelButton ModemCtrl21 = {
    TEXT_ONLY, PROMPT(313, 236)                     /* Stop bits */
};
char far *ModemStopBitsPtr = (char far *)&ModemTxtStopBits;
LabelIcon ModemData = {
    TEXT_ONLY, { 123, 158, 0 }                      /* Use modem */
};
char far *ModemUseModemOff = (char far *)&ButtonImagePart9;
char far *ModemUseModemOn = (char far *)&ButtonImagePart10;
int ModemUseModemPos[2] = {
    -1,0};
char far *ModemUseModemCaption = (char far *)&ModemTxtUseModem;
char ModemUseModemKey[6] = {0};
StateIcon UseModemBox = {
    TOGGLE, { 123, 178, 0 }                         /* Add CR and LF */
};
char far *ModemAddCrLfOff = (char far *)&ButtonImagePart9;
char far *ModemAddCrLfOn = (char far *)&ButtonImagePart10;
int ModemAddCrLfPos[2] = {
    -1,0};
char far *ModemAddCrLfCaption = (char far *)&ModemTxtAddCrLf;
char ModemAddCrLfKey[6] = {0};
StateIcon CrLfBox = {
    TOGGLE, { 123, 198, 0 }                         /* RTS/CTS */
};
char far *ModemRtsCtsOff = (char far *)&ButtonImagePart9;
char far *ModemRtsCtsOn = (char far *)&ButtonImagePart10;
int ModemRtsCtsPos[2] = {
    -1,0};
char far *ModemRtsCtsCaption = (char far *)&ModemTxtRtsCts;
char ModemRtsCtsKey[6] = {0};
StateIcon FlowBox = {
    TOGGLE, { 255, 158, 0 }                         /* Port lock */
};
char far *ModemPortLockOff = (char far *)&ButtonImagePart9;
char far *ModemPortLockOn = (char far *)&ButtonImagePart10;
int ModemPortLockPos[2] = {
    -1,0};
char far *ModemPortLockCaption = (char far *)&ModemTxtPortLock;
char ModemPortLockKey[6] = {0};
StateIcon LockBox = {
    TOGGLE, { 255, 178, 0 }                         /* Local echo */
};
char far *ModemLocalEchoOff = (char far *)&ButtonImagePart9;
char far *ModemLocalEchoOn = (char far *)&ButtonImagePart10;
int ModemLocalEchoPos[2] = {
    -1,0};
char far *ModemLocalEchoCaption = (char far *)&ModemTxtLocalEcho;
char ModemLocalEchoKey[6] = {0};
StateIcon EchoBox = {
    TOGGLE, { 255, 198, 0 }                         /* DTR hangup */
};
char far *ModemDtrHangupOff = (char far *)&ButtonImagePart9;
char far *ModemDtrHangupOn = (char far *)&ButtonImagePart10;
int ModemDtrHangupPos[2] = {
    -1,0};
char far *ModemDtrHangupCaption = (char far *)&ModemTxtDtrHangup;
char ModemDtrHangupKey[6] = {0};
ButtonStateRec HangupBox = TOGGLE;
char ModemLabel1[8] = "  ~O~K  ";
unsigned char ModemLabel2 = 0;
char ModemTxtCancel[9] = "CANCE~L~";
char ModemTxtSave[9] = " SA~V~E ";
char ModemTxtHelp[9] = " ~H~ELP ";
char ModemTxtModemInit[14] = " Modem ~I~nit";
char ModemTxtAutoAnswer[14] = "Auto Ans~w~er";
char ModemTxtModemReset[14] = "Mod~e~m Reset";
char ModemTxtRedialTime[14] = "Redial ~T~ime";
char ModemLabel10[10] = "1       \037";
char ModemLabel11[10] = "115200  \037";
char ModemLabel12[10] = "8       \037";
char ModemLabel13[10] = "Even    \037";
char ModemTxtComPort[14] = "   ~C~om Port";
char ModemTxtBaudRate[14] = "  ~B~aud Rate";
char ModemTxtDataBits[14] = "  ~D~ata Bits";
char ModemTxtParity[14] = "     ~P~arity";
char ModemTxtStopBits[14] = "  ~S~top Bits";
char ModemTxtUseModem[12] = "~U~se Modem";
char ModemTxtAddCrLf[12] = "Add CR/L~F~";
char ModemTxtRtsCts[10] = "~R~TS/CTS";
char ModemTxtPortLock[12] = "Port loc~k~";
char ModemTxtLocalEcho[13] = "Loc~a~l Echo";
char ModemTxtDtrHangup[13] = "DTR han~g~up";
char ModemTxtModemSettingsDialo[22] = "Modem Settings Dialog";
char ModemTxtModemSettings[15] = "Modem Settings";
char ModemTxtComPorts[10] = "COM Ports";
char ModemTxtBaudRates[11] = "Baud Rates";
char ModemTxtDataBits2[10] = "Data Bits";
char ModemTxtParity2[7] = "Parity";
char ModemTxtStopBits2[11] = "Stop Bits";
