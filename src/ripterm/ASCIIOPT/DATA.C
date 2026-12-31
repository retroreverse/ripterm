/* ASCII upload delays. */

#include "RIPTYPES.H"

char AsciioptBuf[5];  /* Shared by EditDelays and GetDelays */
char AsciioptBuf2[5];  /* Shared by EditDelays and GetDelays */
extern char ButtonImagePart9[];  /* Button image part 9 */
extern char ButtonImagePart10[];  /* Button image part 10 */
extern char LineDelayText[5];  /* Line delay text shared across routines */
extern char CharDelayText[5];  /* Character delay text shared across routines */
extern char AsciioptTxtOk[9];  /* Display text for ok */
extern char AsciioptTxtCancel[9];  /* Display text for cancel */
extern char AsciioptTxtLineDelay[18];  /* Display text for line delay */
extern char AsciioptTxtCharacterDelay[18];  /* Display text for character delay */
extern char AsciioptTxtHelp[9];  /* Display text for help */
extern char AsciioptTxtBlankExpansion[18];  /* Display text for blank expansion */
char LineDelayText[5] = "0";  /* Used by EditDelays and GetDelays */
char CharDelayText[5] = "0";  /* Used by EditDelays and GetDelays */
ButtonHead AsciioptOkRect = BUTTON(50, -37, 0);     /* OK */
char far *AsciioptOkPtr = (char far *)&AsciioptTxtOk;  /* Asciiopt ok pointer */
LabelButton AsciioptCtrl = {  /* Asciiopt ctrl */
    LABEL(24, 1), BUTTON(160, -37, 0)               /* Cancel */
};
char far *AsciioptCancelPtr = (char far *)&AsciioptTxtCancel;  /* Asciiopt cancel pointer */
LabelField AsciioptCtrl2 = {  /* Asciiopt ctrl 2 */
    LABEL(46, 0), FIELD(205, 32, 4)                 /* Line delay */
};
char far *AsciioptLineDelayTextPtr = (char far *)&LineDelayText;  /* Asciiopt line delay text pointer */
StateField AsciioptCtrl3 = {  /* Asciiopt ctrl 3 */
    ENTRY(1, 371), FIELD(205, 60, 4)                /* Character delay */
};
char far *AsciioptCharDelayTextPtr = (char far *)&CharDelayText;  /* Asciiopt character delay text pointer */
StateButton AsciioptCtrl4 = {  /* Asciiopt ctrl 4 */
    ENTRY(0, 372), PROMPT(65, 39)                   /* Line delay */
};
char far *AsciioptLineDelayPtr = (char far *)&AsciioptTxtLineDelay;  /* Asciiopt line delay pointer */
LabelButton AsciioptCtrl5 = {  /* Asciiopt ctrl 5 */
    TEXT_ONLY, PROMPT(65, 67)                       /* Character delay */
};
char far *AsciioptCharacterDelayPtr = (char far *)&AsciioptTxtCharacterDelay;  /* Asciiopt character delay pointer */
LabelButton AsciioptCtrl6 = {  /* Asciiopt ctrl 6 */
    TEXT_ONLY, BUTTON(270, -37, 0)                  /* Help */
};
char far *AsciioptHelpPtr = (char far *)&AsciioptTxtHelp;  /* Asciiopt help pointer */
LabelIcon AsciioptData = {  /* Asciiopt data */
    LABEL(0, 0), { 203, 91, 0 }                     /* Blank expansion */
};
char far *AsciioptBlankExpansioOff = (char far *)&ButtonImagePart9;  /* Asciiopt blank expansio off */
char far *AsciioptBlankExpansioOn = (char far *)&ButtonImagePart10;  /* Asciiopt blank expansio on */
int AsciioptBlankExpansioPos[2] = {  /* Asciiopt blank expansio position */
    -1,0};
char far *AsciioptBlankExpansioCaption = (char far
    *)&AsciioptTxtBlankExpansion;
char AsciioptBlankExpansioKey[6] = {0};  /* Asciiopt blank expansio key */
ButtonStateRec AsciioptBlankExpansioState = TOGGLE;  /* Shared by GetDelays and PutDelays */
char AsciioptTxtOk[9] = "  ~O~K  ";  /* Display text for ok */
char AsciioptTxtCancel[9] = "~C~ANCEL";  /* Display text for cancel */
char AsciioptTxtLineDelay[18] = "     ~L~ine Delay";  /* Display text for line delay */
char AsciioptTxtCharacterDelay[18] = "Ch~a~racter Delay";  /* Display text for character delay */
char AsciioptTxtHelp[9] = " ~H~ELP ";  /* Display text for help */
char AsciioptTxtBlankExpansion[18] = "~B~lank Expansion";  /* Display text for blank expansion */
char AsciioptFmtD[3] = "%d";  /* Format template for GetDelays */
char AsciioptTxtAsciiSettings[15] = "ASCII Settings";  /* Display text for EditDelays */
char AsciioptTxtAsciiUploadSettin[22] = "ASCII Upload Settings";  /* Display text for EditDelays */
char AsciioptTxtEnterValueFrom099[25] = "Enter a value from 0-999";  /* Display text for EditDelays */
