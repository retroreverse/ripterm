/* ASCII upload delays. */

#include "RIPTYPES.H"

char AsciioptBuf[5];
char AsciioptBuf2[5];
extern char ButtonImagePart9[];
extern char ButtonImagePart10[];
extern char LineDelayText[5];
extern char CharDelayText[5];
extern char AsciioptTxtOk[9];
extern char AsciioptTxtCancel[9];
extern char AsciioptTxtLineDelay[18];
extern char AsciioptTxtCharacterDelay[18];
extern char AsciioptTxtHelp[9];
extern char AsciioptTxtBlankExpansion[18];
char LineDelayText[5] = "0";
char CharDelayText[5] = "0";
ButtonHead AsciioptOkRect = BUTTON(50, -37, 0);     /* OK */
char far *AsciioptOkPtr = (char far *)&AsciioptTxtOk;
LabelButton AsciioptCtrl = {
    LABEL(24, 1), BUTTON(160, -37, 0)               /* Cancel */
};
char far *AsciioptCancelPtr = (char far *)&AsciioptTxtCancel;
LabelField AsciioptCtrl2 = {
    LABEL(46, 0), FIELD(205, 32, 4)                 /* Line delay */
};
char far *AsciioptLineDelayTextPtr = (char far *)&LineDelayText;
StateField AsciioptCtrl3 = {
    ENTRY(1, 371), FIELD(205, 60, 4)                /* Character delay */
};
char far *AsciioptCharDelayTextPtr = (char far *)&CharDelayText;
StateButton AsciioptCtrl4 = {
    ENTRY(0, 372), PROMPT(65, 39)                   /* Line delay */
};
char far *AsciioptLineDelayPtr = (char far *)&AsciioptTxtLineDelay;
LabelButton AsciioptCtrl5 = {
    TEXT_ONLY, PROMPT(65, 67)                       /* Character delay */
};
char far *AsciioptCharacterDelayPtr = (char far *)&AsciioptTxtCharacterDelay;
LabelButton AsciioptCtrl6 = {
    TEXT_ONLY, BUTTON(270, -37, 0)                  /* Help */
};
char far *AsciioptHelpPtr = (char far *)&AsciioptTxtHelp;
LabelIcon AsciioptData = {
    LABEL(0, 0), { 203, 91, 0 }                     /* Blank expansion */
};
char far *AsciioptBlankExpansioOff = (char far *)&ButtonImagePart9;
char far *AsciioptBlankExpansioOn = (char far *)&ButtonImagePart10;
int AsciioptBlankExpansioPos[2] = {
    -1,0};
char far *AsciioptBlankExpansioCaption = (char far
    *)&AsciioptTxtBlankExpansion;
char AsciioptBlankExpansioKey[6] = {0};
ButtonStateRec AsciioptBlankExpansioState = TOGGLE;
char AsciioptTxtOk[9] = "  ~O~K  ";
char AsciioptTxtCancel[9] = "~C~ANCEL";
char AsciioptTxtLineDelay[18] = "     ~L~ine Delay";
char AsciioptTxtCharacterDelay[18] = "Ch~a~racter Delay";
char AsciioptTxtHelp[9] = " ~H~ELP ";
char AsciioptTxtBlankExpansion[18] = "~B~lank Expansion";
char AsciioptFmtD[3] = "%d";
char AsciioptTxtAsciiSettings[15] = "ASCII Settings";
char AsciioptTxtAsciiUploadSettin[22] = "ASCII Upload Settings";
char AsciioptTxtEnterValueFrom099[25] = "Enter a value from 0-999";
