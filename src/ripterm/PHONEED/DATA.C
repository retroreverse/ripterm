/* Phone entry dialog. */

#include "RIPTYPES.H"

char PhoneEdCtrl[18];
char PhoneEdFlag3;
char PhoneEdFlag4;
char PhoneEdBuf[21];
char PhoneEdFlag5;
char PhoneEdFlag6;
char PhoneEdFlag7;
int GetEntryValue;
int PhoneEdValue2;
int PhoneEdValue3;
char PhoneEdBuf2[25];
char PhoneEdBuf3[25];
extern char ButtonImagePart9[];
extern char ButtonImagePart10[];
extern char EntryPath[];
extern char EntryName[];
extern char EntryPhone[];
extern char PhoneEdTxtOk[15];
extern char PhoneEdTxtQuit[7];
extern char PhoneEdTxtHelp[7];
extern char PhoneEdTxtName[8];
extern char PhoneEdTxtPhone[8];
extern char PhoneEdTxtDir[8];
extern char PhoneEdLabel7[10];
extern char PhoneEdLabel8[10];
extern char PhoneEdLabel9[10];
extern char PhoneEdLabel10[10];
extern char PhoneEdLabel11[10];
extern char PhoneEdTxtComPort[14];
extern char PhoneEdTxtBaudRate[14];
extern char PhoneEdTxtDataBits[14];
extern char PhoneEdTxtParity[14];
extern char PhoneEdTxtStopBits[14];
extern char PhoneEdTxtPrefix[9];
extern char PhoneEdTxtSuffix[9];
extern char PhoneEdTxtModem[8];
ButtonHead PhoneEdOkRect = BUTTON(27, -34, 0);      /* OK */
char far *PhoneEdOkPtr = (char far *)&PhoneEdTxtOk;
int PhoneEdValue4 = 0;
int EditEntryValue = 0;
int EditEntryValue2 = 0;
StateButton GetEntryCtrl = {
    PUSH(24, 1), BUTTON(27, -62, 0)                 /* Quit */
};
char far *PhoneEdQuitPtr = (char far *)&PhoneEdTxtQuit;
LabelButton PhoneEdCtrl2 = {
    LABEL(46, 0), BUTTON(91, -62, 0)                /* Help */
};
char far *PhoneEdHelpPtr = (char far *)&PhoneEdTxtHelp;
LabelField PhoneEdCtrl3 = {
    LABEL(46, 0), FIELD(79, 32, 24)                 /* Name */
};
char far *PhoneEdEntryNamePtr = (char far *)&EntryName;
StateField PhoneEdCtrl4 = {
    ENTRY(1, 522), FIELD(79, 58, 24)                /* Phone */
};
char far *PhoneEdEntryPhonePtr = (char far *)&EntryPhone;
StateField PhoneEdCtrl5 = {
    ENTRY(0, 523), FIELD(79, 84, 12)                /* Directory */
};
char far *PhoneEdEntryPathPtr = (char far *)&EntryPath;
StateButton PhoneEdCtrl6 = {
    ENTRY(0, 524), PROMPT(28, 39)                   /* Name */
};
char far *PhoneEdNamePtr = (char far *)&PhoneEdTxtName;
LabelButton PhoneEdCtrl7 = {
    TEXT_ONLY, PROMPT(28, 65)                       /* Phone */
};
char far *PhoneEdPhonePtr = (char far *)&PhoneEdTxtPhone;
LabelButton PhoneEdCtrl8 = {
    TEXT_ONLY, PROMPT(28, 90)                       /* Directory */
};
char far *PhoneEdDirPtr = (char far *)&PhoneEdTxtDir;
LabelButton PhoneEdCtrl9 = {
    TEXT_ONLY, BUTTON(411, 32, 0)                   /* COM port */
};
char far *PhoneEdLabel7Ptr = (char far *)&PhoneEdLabel7;
LabelButton PhoneEdCtrl10 = {
    LABEL(46, 0), BUTTON(411, 58, 0)                /* Baud rate */
};
char far *PhoneEdLabel8Ptr = (char far *)&PhoneEdLabel8;
LabelButton PhoneEdCtrl11 = {
    LABEL(46, 0), BUTTON(411, 84, 0)                /* Data bits */
};
char far *PhoneEdLabel9Ptr = (char far *)&PhoneEdLabel9;
LabelButton PhoneEdCtrl12 = {
    LABEL(46, 0), BUTTON(411, 110, 0)               /* Parity */
};
char far *PhoneEdLabel10Ptr = (char far *)&PhoneEdLabel10;
LabelButton PhoneEdCtrl13 = {
    LABEL(46, 0), BUTTON(411, 136, 0)               /* Stop bits */
};
char far *PhoneEdLabel7Ptr2 = (char far *)&PhoneEdLabel7;
LabelButton PhoneEdCtrl14 = {
    LABEL(46, 0), BUTTON(225, 110, 0)               /* Prefix */
};
char far *PhoneEdLabel7Ptr3 = (char far *)&PhoneEdLabel7;
LabelButton PhoneEdCtrl15 = {
    LABEL(46, 0), BUTTON(225, 136, 0)               /* Suffix */
};
char far *PhoneEdLabel11Ptr = (char far *)&PhoneEdLabel11;
LabelButton PhoneEdCtrl16 = {
    LABEL(46, 0), PROMPT(315, 39)                   /* COM port */
};
char far *PhoneEdComPortPtr = (char far *)&PhoneEdTxtComPort;
LabelButton PhoneEdCtrl17 = {
    TEXT_ONLY, PROMPT(315, 65)                      /* Baud rate */
};
char far *PhoneEdBaudRatePtr = (char far *)&PhoneEdTxtBaudRate;
LabelButton PhoneEdCtrl18 = {
    TEXT_ONLY, PROMPT(315, 91)                      /* Data bits */
};
char far *PhoneEdDataBitsPtr = (char far *)&PhoneEdTxtDataBits;
LabelButton PhoneEdCtrl19 = {
    TEXT_ONLY, PROMPT(315, 117)                     /* Parity */
};
char far *PhoneEdParityPtr = (char far *)&PhoneEdTxtParity;
LabelButton PhoneEdCtrl20 = {
    TEXT_ONLY, PROMPT(315, 143)                     /* Stop bits */
};
char far *PhoneEdStopBitsPtr = (char far *)&PhoneEdTxtStopBits;
LabelButton PhoneEdCtrl21 = {
    TEXT_ONLY, PROMPT(169, 117)                     /* Prefix */
};
char far *PhoneEdPrefixPtr = (char far *)&PhoneEdTxtPrefix;
LabelButton PhoneEdCtrl22 = {
    TEXT_ONLY, PROMPT(169, 143)                     /* Suffix */
};
char far *PhoneEdSuffixPtr = (char far *)&PhoneEdTxtSuffix;
LabelIcon PhoneEdData = {
    TEXT_ONLY, { 277, 86, 0 }                       /* Modem */
};
char far *PhoneEdModemOff = (char far *)&ButtonImagePart9;
char far *PhoneEdModemOn = (char far *)&ButtonImagePart10;
int PhoneEdModemPos[2] = {
    -1,0};
char far *PhoneEdModemCaption = (char far *)&PhoneEdTxtModem;
char PhoneEdModemKey[6] = {0};
ButtonStateRec PhoneEdModemState = TOGGLE;
char PhoneEdTxtOk[15] = "     ~O~K     ";
char PhoneEdTxtQuit[7] = "~Q~UIT";
char PhoneEdTxtHelp[7] = "~H~ELP";
char PhoneEdTxtName[8] = " ~N~ame";
char PhoneEdTxtPhone[8] = "~P~hone";
char PhoneEdTxtDir[8] = "  D~I~R";
char PhoneEdLabel7[10] = "1       \037";
char PhoneEdLabel8[10] = "115200  \037";
char PhoneEdLabel9[10] = "8       \037";
char PhoneEdLabel10[10] = "Even    \037";
char PhoneEdLabel11[10] = "Default \037";
char PhoneEdTxtComPort[14] = "   ~C~om Port";
char PhoneEdTxtBaudRate[14] = "  ~B~aud Rate";
char PhoneEdTxtDataBits[14] = "  ~D~ata Bits";
char PhoneEdTxtParity[14] = "     P~a~rity";
char PhoneEdTxtStopBits[14] = "  ~S~top Bits";
char PhoneEdTxtPrefix[9] = "Prefi~x~";
char PhoneEdTxtSuffix[9] = "S~u~ffix";
char PhoneEdTxtModem[8] = "Mod~e~m";
char PhoneEdTxtPhoneEditor[13] = "Phone Editor";
char PhoneEdTxtPhoneEntryEditor[19] = "Phone Entry Editor";
char PhoneEdTxtComPorts[10] = "COM Ports";
char PhoneEdTxtBaudRates[11] = "Baud Rates";
char PhoneEdTxtDataBits2[10] = "Data Bits";
char PhoneEdTxtParity2[7] = "Parity";
char PhoneEdTxtStopBits2[10] = "Stop Bits";
char PhoneEdTxtDialingPrefix[15] = "Dialing Prefix";
char PhoneEdTxtDialingSuffix[16] = "Dialing Suffix";
