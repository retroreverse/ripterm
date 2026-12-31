/* Modem setup dialog. */

#include "RIPTYPES.H"

extern char ButtonImagePart9[];  /* Button image part 9 */
extern char ButtonImagePart10[];  /* Button image part 10 */
extern char ModemInit[];  /* Modem initialize shared across routines */
extern char ModemAnswer[];  /* Modem answer shared across routines */
extern char ResetString[];  /* Reset string shared across routines */
extern char DialTime[];  /* Dial time shared across routines */
extern char ModemLabel1[8];  /* Modem label 1 */
extern unsigned char ModemLabel2;  /* Modem label 2 */
extern char ModemTxtCancel[9];  /* Display text for cancel */
extern char ModemTxtSave[9];  /* Display text for save */
extern char ModemTxtHelp[9];  /* Display text for help */
extern char ModemTxtModemInit[14];  /* Display text for modem initialize */
extern char ModemTxtAutoAnswer[14];  /* Display text for auto answer */
extern char ModemTxtModemReset[14];  /* Display text for modem reset */
extern char ModemTxtRedialTime[14];  /* Display text for redial time */
extern char ModemLabel10[10];  /* Modem label 10 */
extern char ModemLabel11[10];  /* Modem label 11 */
extern char ModemLabel12[10];  /* Modem label 12 */
extern char ModemLabel13[10];  /* Modem label 13 */
extern char ModemTxtComPort[14];  /* Display text for com port */
extern char ModemTxtBaudRate[14];  /* Display text for baud rate */
extern char ModemTxtDataBits[14];  /* Display text for data bits */
extern char ModemTxtParity[14];  /* Display text for parity */
extern char ModemTxtStopBits[14];  /* Display text for stop bits */
extern char ModemTxtUseModem[12];  /* Display text for use modem */
extern char ModemTxtAddCrLf[12];  /* Display text for add cr lf */
extern char ModemTxtRtsCts[10];  /* Display text for rts CTS */
extern char ModemTxtPortLock[12];  /* Display text for port lock */
extern char ModemTxtLocalEcho[13];  /* Display text for local echo */
extern char ModemTxtDtrHangup[13];  /* Display text for DTR hangup */
ButtonHead EditModemCtrl = BUTTON(25, -37, 0);      /* OK */
char far *ModemLabel1Ptr = (char far *)&ModemLabel1;  /* Referenced by EditModem */
char ModemBuf[6] = {0};  /* Modem buffer */
StateButton GetModemCtrl = {  /* Referenced by GetModem */
    PUSH(24, 1), BUTTON(100, -37, 0)                /* Cancel */
};
char far *ModemCancelPtr = (char far *)&ModemTxtCancel;  /* Modem cancel pointer */
LabelButton ModemCtrl = {  /* Modem ctrl */
    LABEL(46, 0), BUTTON(175, -37, 0)               /* Save */
};
char far *ModemSavePtr = (char far *)&ModemTxtSave;  /* Modem save pointer */
LabelButton ModemCtrl2 = {  /* Modem ctrl 2 */
    LABEL(46, 0), BUTTON(250, -37, 0)               /* Help */
};
char far *ModemHelpPtr = (char far *)&ModemTxtHelp;  /* Modem help pointer */
LabelButton ModemCtrl3 = {  /* Modem ctrl 3 */
    LABEL(46, 0), PROMPT(251, 10)
};
char far *ModemLabel2Ptr = (char far *)&ModemLabel2;  /* Modem label2 pointer */
LabelField ModemCtrl4 = {  /* Modem ctrl 4 */
    TEXT_ONLY, FIELD(125, 32, 44)                   /* Modem init */
};
char far *ModemModemInitPtr = (char far *)&ModemInit;  /* Modem modem initialize pointer */
StateField ModemCtrl5 = {  /* Modem ctrl 5 */
    ENTRY(1, 302), FIELD(125, 63, 44)               /* Auto answer */
};
char far *ModemModemAnswerPtr = (char far *)&ModemAnswer;  /* Modem modem answer pointer */
StateField ModemCtrl6 = {  /* Modem ctrl 6 */
    ENTRY(0, 303), FIELD(125, 94, 44)               /* Modem reset */
};
char far *ModemResetStringPtr = (char far *)&ResetString;  /* Modem reset string pointer */
StateField ModemCtrl7 = {  /* Modem ctrl 7 */
    ENTRY(0, 304), FIELD(125, 124, 3)               /* Redial time */
};
char far *ModemDialTimePtr = (char far *)&DialTime;  /* Modem dial time pointer */
StateButton ModemCtrl8 = {  /* Modem ctrl 8 */
    ENTRY(0, 355), PROMPT(30, 39)                   /* Modem init */
};
char far *ModemModemInitPtr2 = (char far *)&ModemTxtModemInit;  /* Modem modem initialize pointer 2 */
LabelButton ModemCtrl9 = {  /* Modem ctrl 9 */
    TEXT_ONLY, PROMPT(30, 70)                       /* Auto answer */
};
char far *ModemAutoAnswerPtr = (char far *)&ModemTxtAutoAnswer;  /* Modem auto answer pointer */
LabelButton ModemCtrl10 = {  /* Modem ctrl 10 */
    TEXT_ONLY, PROMPT(30, 100)                      /* Modem reset */
};
char far *ModemModemResetPtr = (char far *)&ModemTxtModemReset;  /* Modem modem reset pointer */
LabelButton ModemCtrl11 = {  /* Modem ctrl 11 */
    TEXT_ONLY, PROMPT(30, 130)                      /* Redial time */
};
char far *ModemRedialTimePtr = (char far *)&ModemTxtRedialTime;  /* Modem redial time pointer */
LabelButton ModemCtrl12 = {  /* Modem ctrl 12 */
    TEXT_ONLY, BUTTON(409, 125, 0)                  /* COM port */
};
char far *ModemLabel10Ptr = (char far *)&ModemLabel10;  /* Referenced by GetModem */
LabelButton ModemCtrl13 = {  /* Modem ctrl 13 */
    LABEL(46, 0), BUTTON(409, 151, 0)               /* Baud rate */
};
char far *ModemLabel11Ptr = (char far *)&ModemLabel11;  /* Referenced by GetModem */
LabelButton ModemCtrl14 = {  /* Modem ctrl 14 */
    LABEL(46, 0), BUTTON(409, 177, 0)               /* Data bits */
};
char far *ModemLabel12Ptr = (char far *)&ModemLabel12;  /* Referenced by GetModem */
LabelButton ModemCtrl15 = {  /* Modem ctrl 15 */
    LABEL(46, 0), BUTTON(409, 203, 0)               /* Parity */
};
char far *ModemLabel13Ptr = (char far *)&ModemLabel13;  /* Referenced by GetModem */
LabelButton ModemCtrl16 = {  /* Modem ctrl 16 */
    LABEL(46, 0), BUTTON(409, 229, 0)               /* Stop bits */
};
char far *ModemLabel10Ptr2 = (char far *)&ModemLabel10;  /* Referenced by GetModem */
LabelButton ModemCtrl17 = {  /* Modem ctrl 17 */
    LABEL(46, 0), PROMPT(313, 132)                  /* COM port */
};
char far *ModemComPortPtr = (char far *)&ModemTxtComPort;  /* Modem com port pointer */
LabelButton ModemCtrl18 = {  /* Modem ctrl 18 */
    TEXT_ONLY, PROMPT(313, 158)                     /* Baud rate */
};
char far *ModemBaudRatePtr = (char far *)&ModemTxtBaudRate;  /* Modem baud rate pointer */
LabelButton ModemCtrl19 = {  /* Modem ctrl 19 */
    TEXT_ONLY, PROMPT(313, 184)                     /* Data bits */
};
char far *ModemDataBitsPtr = (char far *)&ModemTxtDataBits;  /* Modem data bits pointer */
LabelButton ModemCtrl20 = {  /* Modem ctrl 20 */
    TEXT_ONLY, PROMPT(313, 210)                     /* Parity */
};
char far *ModemParityPtr = (char far *)&ModemTxtParity;  /* Modem parity pointer */
LabelButton ModemCtrl21 = {  /* Modem ctrl 21 */
    TEXT_ONLY, PROMPT(313, 236)                     /* Stop bits */
};
char far *ModemStopBitsPtr = (char far *)&ModemTxtStopBits;  /* Modem stop bits pointer */
LabelIcon ModemData = {  /* Modem data */
    TEXT_ONLY, { 123, 158, 0 }                      /* Use modem */
};
char far *ModemUseModemOff = (char far *)&ButtonImagePart9;  /* Modem use modem off */
char far *ModemUseModemOn = (char far *)&ButtonImagePart10;  /* Modem use modem on */
int ModemUseModemPos[2] = {  /* Modem use modem position */
    -1,0};
char far *ModemUseModemCaption = (char far *)&ModemTxtUseModem;  /* Modem use modem caption */
char ModemUseModemKey[6] = {0};  /* Modem use modem key */
StateIcon UseModemBox = {  /* Shared by ApplyModem and GetModem */
    TOGGLE, { 123, 178, 0 }                         /* Add CR and LF */
};
char far *ModemAddCrLfOff = (char far *)&ButtonImagePart9;  /* Modem add cr lf off */
char far *ModemAddCrLfOn = (char far *)&ButtonImagePart10;  /* Modem add cr lf on */
int ModemAddCrLfPos[2] = {  /* Modem add cr lf position */
    -1,0};
char far *ModemAddCrLfCaption = (char far *)&ModemTxtAddCrLf;  /* Modem add cr lf caption */
char ModemAddCrLfKey[6] = {0};  /* Modem add cr lf key */
StateIcon CrLfBox = {  /* Shared by ApplyModem and GetModem */
    TOGGLE, { 123, 198, 0 }                         /* RTS/CTS */
};
char far *ModemRtsCtsOff = (char far *)&ButtonImagePart9;  /* Modem rts CTS off */
char far *ModemRtsCtsOn = (char far *)&ButtonImagePart10;  /* Modem rts CTS on */
int ModemRtsCtsPos[2] = {  /* Modem rts CTS position */
    -1,0};
char far *ModemRtsCtsCaption = (char far *)&ModemTxtRtsCts;  /* Modem rts CTS caption */
char ModemRtsCtsKey[6] = {0};  /* Modem rts CTS key */
StateIcon FlowBox = {  /* Shared by ApplyModem and GetModem */
    TOGGLE, { 255, 158, 0 }                         /* Port lock */
};
char far *ModemPortLockOff = (char far *)&ButtonImagePart9;  /* Modem port lock off */
char far *ModemPortLockOn = (char far *)&ButtonImagePart10;  /* Modem port lock on */
int ModemPortLockPos[2] = {  /* Modem port lock position */
    -1,0};
char far *ModemPortLockCaption = (char far *)&ModemTxtPortLock;  /* Modem port lock caption */
char ModemPortLockKey[6] = {0};  /* Modem port lock key */
StateIcon LockBox = {  /* Shared by ApplyModem and GetModem */
    TOGGLE, { 255, 178, 0 }                         /* Local echo */
};
char far *ModemLocalEchoOff = (char far *)&ButtonImagePart9;  /* Modem local echo off */
char far *ModemLocalEchoOn = (char far *)&ButtonImagePart10;  /* Modem local echo on */
int ModemLocalEchoPos[2] = {  /* Modem local echo position */
    -1,0};
char far *ModemLocalEchoCaption = (char far *)&ModemTxtLocalEcho;  /* Modem local echo caption */
char ModemLocalEchoKey[6] = {0};  /* Modem local echo key */
StateIcon EchoBox = {  /* Shared by ApplyModem and GetModem */
    TOGGLE, { 255, 198, 0 }                         /* DTR hangup */
};
char far *ModemDtrHangupOff = (char far *)&ButtonImagePart9;  /* Modem DTR hangup off */
char far *ModemDtrHangupOn = (char far *)&ButtonImagePart10;  /* Modem DTR hangup on */
int ModemDtrHangupPos[2] = {  /* Modem DTR hangup position */
    -1,0};
char far *ModemDtrHangupCaption = (char far *)&ModemTxtDtrHangup;  /* Modem DTR hangup caption */
char ModemDtrHangupKey[6] = {0};  /* Modem DTR hangup key */
ButtonStateRec HangupBox = TOGGLE;  /* Shared by ApplyModem and GetModem */
char ModemLabel1[8] = "  ~O~K  ";  /* Modem label 1 */
unsigned char ModemLabel2 = 0;  /* Modem label 2 */
char ModemTxtCancel[9] = "CANCE~L~";  /* Display text for cancel */
char ModemTxtSave[9] = " SA~V~E ";  /* Display text for save */
char ModemTxtHelp[9] = " ~H~ELP ";  /* Display text for help */
char ModemTxtModemInit[14] = " Modem ~I~nit";  /* Display text for modem initialize */
char ModemTxtAutoAnswer[14] = "Auto Ans~w~er";  /* Display text for auto answer */
char ModemTxtModemReset[14] = "Mod~e~m Reset";  /* Display text for modem reset */
char ModemTxtRedialTime[14] = "Redial ~T~ime";  /* Display text for redial time */
char ModemLabel10[10] = "1       \037";  /* Modem label 10 */
char ModemLabel11[10] = "115200  \037";  /* Modem label 11 */
char ModemLabel12[10] = "8       \037";  /* Modem label 12 */
char ModemLabel13[10] = "Even    \037";  /* Modem label 13 */
char ModemTxtComPort[14] = "   ~C~om Port";  /* Display text for com port */
char ModemTxtBaudRate[14] = "  ~B~aud Rate";  /* Display text for baud rate */
char ModemTxtDataBits[14] = "  ~D~ata Bits";  /* Display text for data bits */
char ModemTxtParity[14] = "     ~P~arity";  /* Display text for parity */
char ModemTxtStopBits[14] = "  ~S~top Bits";  /* Display text for stop bits */
char ModemTxtUseModem[12] = "~U~se Modem";  /* Display text for use modem */
char ModemTxtAddCrLf[12] = "Add CR/L~F~";  /* Display text for add cr lf */
char ModemTxtRtsCts[10] = "~R~TS/CTS";  /* Display text for rts CTS */
char ModemTxtPortLock[12] = "Port loc~k~";  /* Display text for port lock */
char ModemTxtLocalEcho[13] = "Loc~a~l Echo";  /* Display text for local echo */
char ModemTxtDtrHangup[13] = "DTR han~g~up";  /* Display text for DTR hangup */
char ModemTxtModemSettingsDialo[22] = "Modem Settings Dialog";  /* Display text for EditModem */
char ModemTxtModemSettings[15] = "Modem Settings";  /* Display text for EditModem */
char ModemTxtComPorts[10] = "COM Ports";  /* Display text for EditModem */
char ModemTxtBaudRates[11] = "Baud Rates";  /* Display text for EditModem */
char ModemTxtDataBits2[10] = "Data Bits";  /* Display text for EditModem */
char ModemTxtParity2[7] = "Parity";  /* Display text for EditModem */
char ModemTxtStopBits2[11] = "Stop Bits";  /* Display text for EditModem */
