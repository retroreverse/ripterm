/* Modem dial strings. */

#include "RIPTYPES.H"

char PrefixLabel15[36];  /* Shared by GetPrefixes and PutPrefixes */
char PrefixLabel14[36];  /* Shared by GetPrefixes and PutPrefixes */
char PrefixLabel13[36];  /* Shared by GetPrefixes and PutPrefixes */
char PrefixLabel12[16];  /* Shared by GetPrefixes and PutPrefixes */
char PrefixLabel11[16];  /* Shared by GetPrefixes and PutPrefixes */
char PrefixLabel10[16];  /* Shared by GetPrefixes and PutPrefixes */
extern char ButtonImagePart11[];  /* Button image part 11 */
extern char ButtonImagePart12[];  /* Button image part 12 */
extern char PrefixTxtOk[9];  /* Display text for ok */
extern char PrefixTxtCancel[9];  /* Display text for cancel */
extern char PrefixTxtHelp[9];  /* Display text for help */
extern char PrefixTxt1[2];  /* Display text for 1 */
extern char PrefixTxt2[2];  /* Display text for 2 */
extern char PrefixTxt3[2];  /* Display text for 3 */
extern char PrefixTxtText[2];  /* Display text for text */
extern char PrefixTxtB[2];  /* Display text for b */
extern char PrefixTxtC[2];  /* Display text for c */
ButtonHead PrefixOkRect = BUTTON(107, -37, 0);      /* OK */
char far *PrefixOkPtr = (char far *)&PrefixTxtOk;  /* Prefix ok pointer */
char PrefixBuf[6] = {0};  /* Prefix buffer */
StateButton PrefixCtrl = {  /* Shared by EditPrefixes and GetPrefixes */
    PUSH(0, 1), BUTTON(438, -37, 0)                 /* Cancel */
};
char far *PrefixCancelPtr = (char far *)&PrefixTxtCancel;  /* Prefix cancel pointer */
LabelButton PrefixCtrl2 = {  /* Prefix ctrl 2 */
    LABEL(0, 0), BUTTON(275, -37, 0)                /* Help */
};
char far *PrefixHelpPtr = (char far *)&PrefixTxtHelp;  /* Prefix help pointer */
LabelField PrefixCtrl3 = {  /* Prefix ctrl 3 */
    LABEL(0, 0), FIELD(66, 54, 35)                  /* Prefix 1 */
};
char far *PrefixLabel15Ptr = (char far *)&PrefixLabel15;  /* Prefix label15 pointer */
StateField PrefixCtrl4 = {  /* Prefix ctrl 4 */
    ENTRY(1, 548), FIELD(66, 81, 35)                /* Prefix 2 */
};
char far *PrefixLabel14Ptr = (char far *)&PrefixLabel14;  /* Prefix label14 pointer */
StateField PrefixCtrl5 = {  /* Prefix ctrl 5 */
    ENTRY(0, 548), FIELD(66, 108, 35)               /* Prefix 3 */
};
char far *PrefixLabel13Ptr = (char far *)&PrefixLabel13;  /* Prefix label13 pointer */
StateIcon PrefixTable = {  /* Prefix table */
    ENTRY(0, 548), { 46, 60, 0 }                    /* Select 1 */
};
char far *PrefixButtonImagePart11Ptr = (char far *)&ButtonImagePart11;  /* Prefix button image part11 pointer */
char far *PrefixButtonImagePart12Ptr = (char far *)&ButtonImagePart12;  /* Prefix button image part12 pointer */
int PrefixTable2[2] = {  /* Prefix table 2 */
    -1,0};
char far *Prefix1Ptr = (char far *)&PrefixTxt1;  /* Prefix1 pointer */
char PrefixBuf2[6] = {0};  /* Prefix buffer 2 */
StateIcon PrefixCtrl6 = {  /* Used by EditPrefixes and GetPrefixes */
    TOGGLE, { 46, 87, 0 }                           /* Select 2 */
};
char far *PrefixButtonImagePart11Ptr2 = (char far *)&ButtonImagePart11;  /* Prefix button image part11 pointer 2 */
char far *PrefixButtonImagePart12Ptr2 = (char far *)&ButtonImagePart12;  /* Prefix button image part12 pointer 2 */
int PrefixTable3[2] = {  /* Prefix table 3 */
    -1,0};
char far *Prefix2Ptr = (char far *)&PrefixTxt2;  /* Prefix2 pointer */
char PrefixBuf3[6] = {0};  /* Prefix buffer 3 */
StateIcon PrefixCtrl7 = {  /* Used by EditPrefixes and GetPrefixes */
    TOGGLE, { 46, 114, 0 }                          /* Select 3 */
};
char far *PrefixButtonImagePart11Ptr3 = (char far *)&ButtonImagePart11;  /* Prefix button image part11 pointer 3 */
char far *PrefixButtonImagePart12Ptr3 = (char far *)&ButtonImagePart12;  /* Prefix button image part12 pointer 3 */
int PrefixTable4[2] = {  /* Prefix table 4 */
    -1,0};
char far *Prefix3Ptr = (char far *)&PrefixTxt3;  /* Prefix3 pointer */
char PrefixBuf4[6] = {0};  /* Prefix buffer 4 */
StateField PrefixCtrl8 = {  /* Used by EditPrefixes and GetPrefixes */
    TOGGLE, FIELD(441, 54, 15)                      /* Suffix A */
};
char far *PrefixLabel12Ptr = (char far *)&PrefixLabel12;  /* Prefix label12 pointer */
StateField PrefixCtrl9 = {  /* Prefix ctrl 9 */
    ENTRY(1, 549), FIELD(441, 81, 15)               /* Suffix B */
};
char far *PrefixLabel11Ptr = (char far *)&PrefixLabel11;  /* Prefix label11 pointer */
StateField PrefixCtrl10 = {  /* Prefix ctrl 10 */
    ENTRY(0, 549), FIELD(441, 108, 15)              /* Suffix C */
};
char far *PrefixLabel10Ptr = (char far *)&PrefixLabel10;  /* Prefix label10 pointer */
StateIcon PrefixTable5 = {  /* Prefix table 5 */
    ENTRY(0, 549), { 421, 60, 0 }                   /* Select A */
};
char far *PrefixButtonImagePart11Ptr4 = (char far *)&ButtonImagePart11;  /* Prefix button image part11 pointer 4 */
char far *PrefixButtonImagePart12Ptr4 = (char far *)&ButtonImagePart12;  /* Prefix button image part12 pointer 4 */
int PrefixTable6[2] = {  /* Prefix table 6 */
    -1,0};
char far *PrefixTextPtr = (char far *)&PrefixTxtText;  /* Prefix text pointer */
char PrefixBuf5[6] = {0};  /* Prefix buffer 5 */
StateIcon PrefixCtrl11 = {  /* Used by EditPrefixes and GetPrefixes */
    TOGGLE, { 421, 87, 0 }                          /* Select B */
};
char far *PrefixButtonImagePart11Ptr5 = (char far *)&ButtonImagePart11;  /* Prefix button image part11 pointer 5 */
char far *PrefixButtonImagePart12Ptr5 = (char far *)&ButtonImagePart12;  /* Prefix button image part12 pointer 5 */
int PrefixTable7[2] = {  /* Prefix table 7 */
    -1,0};
char far *PrefixBPtr = (char far *)&PrefixTxtB;  /* Prefix b pointer */
char PrefixBuf6[6] = {0};  /* Prefix buffer 6 */
StateIcon PrefixCtrl12 = {  /* Used by EditPrefixes and GetPrefixes */
    TOGGLE, { 421, 114, 0 }                         /* Select C */
};
char far *PrefixButtonImagePart11Ptr6 = (char far *)&ButtonImagePart11;  /* Prefix button image part11 pointer 6 */
char far *PrefixButtonImagePart12Ptr6 = (char far *)&ButtonImagePart12;  /* Prefix button image part12 pointer 6 */
int PrefixTable8[2] = {  /* Prefix table 8 */
    -1,0};
char far *PrefixCPtr = (char far *)&PrefixTxtC;  /* Prefix c pointer */
char PrefixBuf7[6] = {0};  /* Prefix buffer 7 */
ButtonStateRec PrefixData = TOGGLE;  /* Used by EditPrefixes and GetPrefixes */
char PrefixTxtOk[9] = "  O~K~  ";  /* Display text for ok */
char PrefixTxtCancel[9] = "CANCE~L~";  /* Display text for cancel */
char PrefixTxtHelp[9] = " ~H~ELP ";  /* Display text for help */
char PrefixTxt1[2] = "1";  /* Display text for 1 */
char PrefixTxt2[2] = "2";  /* Display text for 2 */
char PrefixTxt3[2] = "3";  /* Display text for 3 */
char PrefixTxtText[2] = "A";  /* Display text for text */
char PrefixTxtB[2] = "B";  /* Display text for b */
char PrefixTxtC[2] = "C";  /* Display text for c */
char PrefixTxtPrefixSuffixEditor[21] = "Prefix/Suffix Editor";  /* Display text for EditPrefixes */
char PrefixTxtModemPrefixSuffixE[27] = "Modem Prefix/Suffix Editor";  /* Display text for EditPrefixes */
char PrefixTxtModemPrefixes[15] = "Modem Prefixes";  /* Display text for EditPrefixes */
char PrefixTxtModemSuffixes[16] = "Modem Suffixes";  /* Display text for EditPrefixes */
