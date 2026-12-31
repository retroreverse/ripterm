/* Modem dial strings. */

#include "RIPTYPES.H"

char PrefixLabel15[36];
char PrefixLabel14[36];
char PrefixLabel13[36];
char PrefixLabel12[16];
char PrefixLabel11[16];
char PrefixLabel10[16];
extern char ButtonImagePart11[];
extern char ButtonImagePart12[];
extern char PrefixTxtOk[9];
extern char PrefixTxtCancel[9];
extern char PrefixTxtHelp[9];
extern char PrefixTxt1[2];
extern char PrefixTxt2[2];
extern char PrefixTxt3[2];
extern char PrefixTxtText[2];
extern char PrefixTxtB[2];
extern char PrefixTxtC[2];
ButtonHead PrefixOkRect = BUTTON(107, -37, 0);      /* OK */
char far *PrefixOkPtr = (char far *)&PrefixTxtOk;
char PrefixBuf[6] = {0};
StateButton PrefixCtrl = {
    PUSH(0, 1), BUTTON(438, -37, 0)                 /* Cancel */
};
char far *PrefixCancelPtr = (char far *)&PrefixTxtCancel;
LabelButton PrefixCtrl2 = {
    LABEL(0, 0), BUTTON(275, -37, 0)                /* Help */
};
char far *PrefixHelpPtr = (char far *)&PrefixTxtHelp;
LabelField PrefixCtrl3 = {
    LABEL(0, 0), FIELD(66, 54, 35)                  /* Prefix 1 */
};
char far *PrefixLabel15Ptr = (char far *)&PrefixLabel15;
StateField PrefixCtrl4 = {
    ENTRY(1, 548), FIELD(66, 81, 35)                /* Prefix 2 */
};
char far *PrefixLabel14Ptr = (char far *)&PrefixLabel14;
StateField PrefixCtrl5 = {
    ENTRY(0, 548), FIELD(66, 108, 35)               /* Prefix 3 */
};
char far *PrefixLabel13Ptr = (char far *)&PrefixLabel13;
StateIcon PrefixTable = {
    ENTRY(0, 548), { 46, 60, 0 }                    /* Select 1 */
};
char far *PrefixButtonImagePart11Ptr = (char far *)&ButtonImagePart11;
char far *PrefixButtonImagePart12Ptr = (char far *)&ButtonImagePart12;
int PrefixTable2[2] = {
    -1,0};
char far *Prefix1Ptr = (char far *)&PrefixTxt1;
char PrefixBuf2[6] = {0};
StateIcon PrefixCtrl6 = {
    TOGGLE, { 46, 87, 0 }                           /* Select 2 */
};
char far *PrefixButtonImagePart11Ptr2 = (char far *)&ButtonImagePart11;
char far *PrefixButtonImagePart12Ptr2 = (char far *)&ButtonImagePart12;
int PrefixTable3[2] = {
    -1,0};
char far *Prefix2Ptr = (char far *)&PrefixTxt2;
char PrefixBuf3[6] = {0};
StateIcon PrefixCtrl7 = {
    TOGGLE, { 46, 114, 0 }                          /* Select 3 */
};
char far *PrefixButtonImagePart11Ptr3 = (char far *)&ButtonImagePart11;
char far *PrefixButtonImagePart12Ptr3 = (char far *)&ButtonImagePart12;
int PrefixTable4[2] = {
    -1,0};
char far *Prefix3Ptr = (char far *)&PrefixTxt3;
char PrefixBuf4[6] = {0};
StateField PrefixCtrl8 = {
    TOGGLE, FIELD(441, 54, 15)                      /* Suffix A */
};
char far *PrefixLabel12Ptr = (char far *)&PrefixLabel12;
StateField PrefixCtrl9 = {
    ENTRY(1, 549), FIELD(441, 81, 15)               /* Suffix B */
};
char far *PrefixLabel11Ptr = (char far *)&PrefixLabel11;
StateField PrefixCtrl10 = {
    ENTRY(0, 549), FIELD(441, 108, 15)              /* Suffix C */
};
char far *PrefixLabel10Ptr = (char far *)&PrefixLabel10;
StateIcon PrefixTable5 = {
    ENTRY(0, 549), { 421, 60, 0 }                   /* Select A */
};
char far *PrefixButtonImagePart11Ptr4 = (char far *)&ButtonImagePart11;
char far *PrefixButtonImagePart12Ptr4 = (char far *)&ButtonImagePart12;
int PrefixTable6[2] = {
    -1,0};
char far *PrefixTextPtr = (char far *)&PrefixTxtText;
char PrefixBuf5[6] = {0};
StateIcon PrefixCtrl11 = {
    TOGGLE, { 421, 87, 0 }                          /* Select B */
};
char far *PrefixButtonImagePart11Ptr5 = (char far *)&ButtonImagePart11;
char far *PrefixButtonImagePart12Ptr5 = (char far *)&ButtonImagePart12;
int PrefixTable7[2] = {
    -1,0};
char far *PrefixBPtr = (char far *)&PrefixTxtB;
char PrefixBuf6[6] = {0};
StateIcon PrefixCtrl12 = {
    TOGGLE, { 421, 114, 0 }                         /* Select C */
};
char far *PrefixButtonImagePart11Ptr6 = (char far *)&ButtonImagePart11;
char far *PrefixButtonImagePart12Ptr6 = (char far *)&ButtonImagePart12;
int PrefixTable8[2] = {
    -1,0};
char far *PrefixCPtr = (char far *)&PrefixTxtC;
char PrefixBuf7[6] = {0};
ButtonStateRec PrefixData = TOGGLE;
char PrefixTxtOk[9] = "  O~K~  ";
char PrefixTxtCancel[9] = "CANCE~L~";
char PrefixTxtHelp[9] = " ~H~ELP ";
char PrefixTxt1[2] = "1";
char PrefixTxt2[2] = "2";
char PrefixTxt3[2] = "3";
char PrefixTxtText[2] = "A";
char PrefixTxtB[2] = "B";
char PrefixTxtC[2] = "C";
char PrefixTxtPrefixSuffixEditor[21] = "Prefix/Suffix Editor";
char PrefixTxtModemPrefixSuffixE[27] = "Modem Prefix/Suffix Editor";
char PrefixTxtModemPrefixes[15] = "Modem Prefixes";
char PrefixTxtModemSuffixes[16] = "Modem Suffixes";
