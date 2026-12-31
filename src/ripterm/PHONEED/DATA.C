/* Phone entry dialog. */

#include "RIPTYPES.H"

char PhoneEdCtrl[18];  /* Shared by GetEntry and PutEntry */
char PhoneEdFlag3;  /* Shared by GetEntry and PutEntry */
char PhoneEdFlag4;  /* Shared by GetEntry and PutEntry */
char PhoneEdBuf[21];  /* Shared by GetEntry and PutEntry */
char PhoneEdFlag5;  /* Shared by GetEntry and PutEntry */
char PhoneEdFlag6;  /* Shared by GetEntry and PutEntry */
char PhoneEdFlag7;  /* Shared by GetEntry and PutEntry */
int GetEntryValue;  /* Get entry value */
int PhoneEdValue2;  /* Shared by GetEntry and PutEntry */
int PhoneEdValue3;  /* Shared by GetEntry and PutEntry */
char PhoneEdBuf2[25];  /* Shared by GetEntry and PutEntry */
char PhoneEdBuf3[25];  /* Shared by GetEntry and PutEntry */
extern char ButtonImagePart9[];  /* Button image part 9 */
extern char ButtonImagePart10[];  /* Button image part 10 */
extern char EntryPath[];  /* Shared by GetEntry and PutEntry */
extern char EntryName[];  /* Shared by GetEntry and PutEntry */
extern char EntryPhone[];  /* Shared by GetEntry and PutEntry */
extern char PhoneEdTxtOk[15];  /* Display text for ok */
extern char PhoneEdTxtQuit[7];  /* Display text for quit */
extern char PhoneEdTxtHelp[7];  /* Display text for help */
extern char PhoneEdTxtName[8];  /* Display text for name */
extern char PhoneEdTxtPhone[8];  /* Display text for phone */
extern char PhoneEdTxtDir[8];  /* Display text for directory */
extern char PhoneEdLabel7[10];  /* Phone ed label 7 */
extern char PhoneEdLabel8[10];  /* Phone ed label 8 */
extern char PhoneEdLabel9[10];  /* Phone ed label 9 */
extern char PhoneEdLabel10[10];  /* Phone ed label 10 */
extern char PhoneEdLabel11[10];  /* Phone ed label 11 */
extern char PhoneEdTxtComPort[14];  /* Display text for com port */
extern char PhoneEdTxtBaudRate[14];  /* Display text for baud rate */
extern char PhoneEdTxtDataBits[14];  /* Display text for data bits */
extern char PhoneEdTxtParity[14];  /* Display text for parity */
extern char PhoneEdTxtStopBits[14];  /* Display text for stop bits */
extern char PhoneEdTxtPrefix[9];  /* Display text for prefix */
extern char PhoneEdTxtSuffix[9];  /* Display text for suffix */
extern char PhoneEdTxtModem[8];  /* Display text for modem */
ButtonHead PhoneEdOkRect = BUTTON(27, -34, 0);      /* OK */
char far *PhoneEdOkPtr = (char far *)&PhoneEdTxtOk;  /* Referenced by EditEntry */
int PhoneEdValue4 = 0;  /* Phone ed value 4 */
int EditEntryValue = 0;  /* Referenced by EditEntry */
int EditEntryValue2 = 0;  /* Edit entry value 2 */
StateButton GetEntryCtrl = {  /* Referenced by GetEntry */
    PUSH(24, 1), BUTTON(27, -62, 0)                 /* Quit */
};
char far *PhoneEdQuitPtr = (char far *)&PhoneEdTxtQuit;  /* Phone ed quit pointer */
LabelButton PhoneEdCtrl2 = {  /* Phone ed ctrl 2 */
    LABEL(46, 0), BUTTON(91, -62, 0)                /* Help */
};
char far *PhoneEdHelpPtr = (char far *)&PhoneEdTxtHelp;  /* Phone ed help pointer */
LabelField PhoneEdCtrl3 = {  /* Phone ed ctrl 3 */
    LABEL(46, 0), FIELD(79, 32, 24)                 /* Name */
};
char far *PhoneEdEntryNamePtr = (char far *)&EntryName;  /* Phone ed entry name pointer */
StateField PhoneEdCtrl4 = {  /* Phone ed ctrl 4 */
    ENTRY(1, 522), FIELD(79, 58, 24)                /* Phone */
};
char far *PhoneEdEntryPhonePtr = (char far *)&EntryPhone;  /* Phone ed entry phone pointer */
StateField PhoneEdCtrl5 = {  /* Phone ed ctrl 5 */
    ENTRY(0, 523), FIELD(79, 84, 12)                /* Directory */
};
char far *PhoneEdEntryPathPtr = (char far *)&EntryPath;  /* Phone ed entry path pointer */
StateButton PhoneEdCtrl6 = {  /* Phone ed ctrl 6 */
    ENTRY(0, 524), PROMPT(28, 39)                   /* Name */
};
char far *PhoneEdNamePtr = (char far *)&PhoneEdTxtName;  /* Phone ed name pointer */
LabelButton PhoneEdCtrl7 = {  /* Phone ed ctrl 7 */
    TEXT_ONLY, PROMPT(28, 65)                       /* Phone */
};
char far *PhoneEdPhonePtr = (char far *)&PhoneEdTxtPhone;  /* Phone ed phone pointer */
LabelButton PhoneEdCtrl8 = {  /* Phone ed ctrl 8 */
    TEXT_ONLY, PROMPT(28, 90)                       /* Directory */
};
char far *PhoneEdDirPtr = (char far *)&PhoneEdTxtDir;  /* Phone ed directory pointer */
LabelButton PhoneEdCtrl9 = {  /* Phone ed ctrl 9 */
    TEXT_ONLY, BUTTON(411, 32, 0)                   /* COM port */
};
char far *PhoneEdLabel7Ptr = (char far *)&PhoneEdLabel7;  /* Referenced by GetEntry */
LabelButton PhoneEdCtrl10 = {  /* Phone ed ctrl 10 */
    LABEL(46, 0), BUTTON(411, 58, 0)                /* Baud rate */
};
char far *PhoneEdLabel8Ptr = (char far *)&PhoneEdLabel8;  /* Referenced by GetEntry */
LabelButton PhoneEdCtrl11 = {  /* Phone ed ctrl 11 */
    LABEL(46, 0), BUTTON(411, 84, 0)                /* Data bits */
};
char far *PhoneEdLabel9Ptr = (char far *)&PhoneEdLabel9;  /* Referenced by GetEntry */
LabelButton PhoneEdCtrl12 = {  /* Phone ed ctrl 12 */
    LABEL(46, 0), BUTTON(411, 110, 0)               /* Parity */
};
char far *PhoneEdLabel10Ptr = (char far *)&PhoneEdLabel10;  /* Referenced by GetEntry */
LabelButton PhoneEdCtrl13 = {  /* Phone ed ctrl 13 */
    LABEL(46, 0), BUTTON(411, 136, 0)               /* Stop bits */
};
char far *PhoneEdLabel7Ptr2 = (char far *)&PhoneEdLabel7;  /* Referenced by GetEntry */
LabelButton PhoneEdCtrl14 = {  /* Phone ed ctrl 14 */
    LABEL(46, 0), BUTTON(225, 110, 0)               /* Prefix */
};
char far *PhoneEdLabel7Ptr3 = (char far *)&PhoneEdLabel7;  /* Referenced by GetEntry */
LabelButton PhoneEdCtrl15 = {  /* Phone ed ctrl 15 */
    LABEL(46, 0), BUTTON(225, 136, 0)               /* Suffix */
};
char far *PhoneEdLabel11Ptr = (char far *)&PhoneEdLabel11;  /* Referenced by GetEntry */
LabelButton PhoneEdCtrl16 = {  /* Phone ed ctrl 16 */
    LABEL(46, 0), PROMPT(315, 39)                   /* COM port */
};
char far *PhoneEdComPortPtr = (char far *)&PhoneEdTxtComPort;  /* Phone ed com port pointer */
LabelButton PhoneEdCtrl17 = {  /* Phone ed ctrl 17 */
    TEXT_ONLY, PROMPT(315, 65)                      /* Baud rate */
};
char far *PhoneEdBaudRatePtr = (char far *)&PhoneEdTxtBaudRate;  /* Phone ed baud rate pointer */
LabelButton PhoneEdCtrl18 = {  /* Phone ed ctrl 18 */
    TEXT_ONLY, PROMPT(315, 91)                      /* Data bits */
};
char far *PhoneEdDataBitsPtr = (char far *)&PhoneEdTxtDataBits;  /* Phone ed data bits pointer */
LabelButton PhoneEdCtrl19 = {  /* Phone ed ctrl 19 */
    TEXT_ONLY, PROMPT(315, 117)                     /* Parity */
};
char far *PhoneEdParityPtr = (char far *)&PhoneEdTxtParity;  /* Phone ed parity pointer */
LabelButton PhoneEdCtrl20 = {  /* Phone ed ctrl 20 */
    TEXT_ONLY, PROMPT(315, 143)                     /* Stop bits */
};
char far *PhoneEdStopBitsPtr = (char far *)&PhoneEdTxtStopBits;  /* Phone ed stop bits pointer */
LabelButton PhoneEdCtrl21 = {  /* Phone ed ctrl 21 */
    TEXT_ONLY, PROMPT(169, 117)                     /* Prefix */
};
char far *PhoneEdPrefixPtr = (char far *)&PhoneEdTxtPrefix;  /* Phone ed prefix pointer */
LabelButton PhoneEdCtrl22 = {  /* Phone ed ctrl 22 */
    TEXT_ONLY, PROMPT(169, 143)                     /* Suffix */
};
char far *PhoneEdSuffixPtr = (char far *)&PhoneEdTxtSuffix;  /* Phone ed suffix pointer */
LabelIcon PhoneEdData = {  /* Phone ed data */
    TEXT_ONLY, { 277, 86, 0 }                       /* Modem */
};
char far *PhoneEdModemOff = (char far *)&ButtonImagePart9;  /* Phone ed modem off */
char far *PhoneEdModemOn = (char far *)&ButtonImagePart10;  /* Phone ed modem on */
int PhoneEdModemPos[2] = {  /* Phone ed modem position */
    -1,0};
char far *PhoneEdModemCaption = (char far *)&PhoneEdTxtModem;  /* Phone ed modem caption */
char PhoneEdModemKey[6] = {0};  /* Phone ed modem key */
ButtonStateRec PhoneEdModemState = TOGGLE;  /* Shared by GetEntry and PutEntry */
char PhoneEdTxtOk[15] = "     ~O~K     ";  /* Display text for ok */
char PhoneEdTxtQuit[7] = "~Q~UIT";  /* Display text for quit */
char PhoneEdTxtHelp[7] = "~H~ELP";  /* Display text for help */
char PhoneEdTxtName[8] = " ~N~ame";  /* Display text for name */
char PhoneEdTxtPhone[8] = "~P~hone";  /* Display text for phone */
char PhoneEdTxtDir[8] = "  D~I~R";  /* Display text for directory */
char PhoneEdLabel7[10] = "1       \037";  /* Phone ed label 7 */
char PhoneEdLabel8[10] = "115200  \037";  /* Phone ed label 8 */
char PhoneEdLabel9[10] = "8       \037";  /* Phone ed label 9 */
char PhoneEdLabel10[10] = "Even    \037";  /* Phone ed label 10 */
char PhoneEdLabel11[10] = "Default \037";  /* Phone ed label 11 */
char PhoneEdTxtComPort[14] = "   ~C~om Port";  /* Display text for com port */
char PhoneEdTxtBaudRate[14] = "  ~B~aud Rate";  /* Display text for baud rate */
char PhoneEdTxtDataBits[14] = "  ~D~ata Bits";  /* Display text for data bits */
char PhoneEdTxtParity[14] = "     P~a~rity";  /* Display text for parity */
char PhoneEdTxtStopBits[14] = "  ~S~top Bits";  /* Display text for stop bits */
char PhoneEdTxtPrefix[9] = "Prefi~x~";  /* Display text for prefix */
char PhoneEdTxtSuffix[9] = "S~u~ffix";  /* Display text for suffix */
char PhoneEdTxtModem[8] = "Mod~e~m";  /* Display text for modem */
char PhoneEdTxtPhoneEditor[13] = "Phone Editor";  /* Display text for EditEntry */
char PhoneEdTxtPhoneEntryEditor[19] = "Phone Entry Editor";  /* Display text for EditEntry */
char PhoneEdTxtComPorts[10] = "COM Ports";  /* Display text for EditEntry */
char PhoneEdTxtBaudRates[11] = "Baud Rates";  /* Display text for EditEntry */
char PhoneEdTxtDataBits2[10] = "Data Bits";  /* Display text for EditEntry */
char PhoneEdTxtParity2[7] = "Parity";  /* Display text for EditEntry */
char PhoneEdTxtStopBits2[10] = "Stop Bits";  /* Display text for EditEntry */
char PhoneEdTxtDialingPrefix[15] = "Dialing Prefix";  /* Display text for EditEntry */
char PhoneEdTxtDialingSuffix[16] = "Dialing Suffix";  /* Display text for EditEntry */
