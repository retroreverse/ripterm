/* Keyboard macro editor. */

#include "RIPTYPES.H"

char MacroKeyNameBuf[80];
char MacroLineBuf[128];
extern char ButtonImagePart2[];
extern char ButtonImagePart4[];
extern char MacroLabel1[19];
extern char MacroLabel2[9];
extern char MacroTxtDelete[11];
extern char MacroTxtClear[11];
extern char MacroTxtSave[11];
extern char MacroTxtLoad[11];
extern char MacroTxtOk[11];
extern char MacroTxtCancel[11];
char MacroTxtTL[4] = "t-L";
int MacroTop = 0;
int MacroHomeValue = 0;
char MacroBuf[4] = {0};
char MacroBuf2[4] = {0};
char MacroBuf3[4] = {0};
char MacroBuf4[4] = {0};
char MacroBuf5[4] = {0};
int MacroTable[9] = {
    213,24,0,0,0,0,0,0,0};
char far *MacroLabel1Ptr = (char far *)&MacroLabel1;
char MacroBuf6[6] = {0};
StateButton MacroMarks = {
    { {0}, {0,0,-1} }, BUTTON(40, -173, 3)          /* Macro list */
};
char AllocMacroRowsBuf[10] = {0};
StateButton MacroCtrl = {
    TOGGLE, BUTTON(40, -157, 3)
};
ListRow AllocMacroRowsCtrl = {
    0, { 0, 0, TOGGLE }, BUTTON(40, -141, 3)
};
ListRow AllocMacroRowsCtrl2 = {
    0, { 0, 0, TOGGLE }, BUTTON(40, -125, 3)
};
ListRow AllocMacroRowsCtrl3 = {
    0, { 0, 0, TOGGLE }, BUTTON(40, -109, 3)
};
char AllocMacroRowsBuf2[10] = {0};
StateButton ShiftMarksUpCtrl = {
    TOGGLE, BUTTON(-125, -186, 0)                   /* Edit */
};
char far *MacroLabel2Ptr = (char far *)&MacroLabel2;
LabelButton MacroCtrl2 = {
    LABEL(0, 0), BUTTON(-125, -164, 0)              /* Delete */
};
char far *MacroDeletePtr = (char far *)&MacroTxtDelete;
LabelButton MacroCtrl3 = {
    LABEL(0, 0), BUTTON(-125, -142, 0)              /* Clear */
};
char far *MacroClearPtr = (char far *)&MacroTxtClear;
LabelButton MacroCtrl4 = {
    LABEL(0, 0), BUTTON(-125, -120, 0)              /* Save */
};
char far *MacroSavePtr = (char far *)&MacroTxtSave;
LabelButton MacroCtrl5 = {
    LABEL(0, 0), BUTTON(-125, -98, 0)               /* Load */
};
char far *MacroLoadPtr = (char far *)&MacroTxtLoad;
LabelIcon MacroData = {
    LABEL(0, 0), { 417, 56, 0 }                     /* Up */
};
char far *MacroButtonImagePart4Ptr = (char far *)&ButtonImagePart4;
ScrollIcon MacroCtrl6 = {
    0, { PICTURE(0), { 417, 120, 0 } }              /* Down */
};
char far *MacroButtonImagePart2Ptr = (char far *)&ButtonImagePart2;
ScrollButton MacroData2 = {
    0, PICTURE(0), BUTTON(125, -60, 0)              /* OK */
};
char far *MacroOkPtr = (char far *)&MacroTxtOk;
LabelButton MacroCtrl7 = {
    LABEL(0, 1), BUTTON(-240, -60, 0)               /* Cancel */
};
char far *MacroCancelPtr = (char far *)&MacroTxtCancel;
ButtonStyle MacroCancelStyle = LABEL(0, 0);
char MacroLabel1[19] = "RIPterm Macro Edito";
unsigned char ReadMacrosFlag = 114;
unsigned char MacroFlag = 0;
char MacroLabel2[9] = "  ~E~DIT ";
char MacroTxtBlank[2] = " ";
char MacroTxtDelete[11] = " ~D~ELETE ";
char MacroTxtClear[11] = " CLEA~R~  ";
char MacroTxtSave[11] = "  ~S~AVE  ";
char MacroTxtLoad[11] = "  ~L~OAD  ";
char MacroTxtOk[11] = "   ~O~K   ";
char MacroTxtCancel[11] = " ~C~ANCEL ";
char MacroTxtNoNode[10] = "<NO-NODE>";
char MacroTxtNoData[10] = "<NO-DATA>";
char MacroFmtS[5] = "%s: ";
char MacroTxtNoOutput[12] = "<NO-OUTPUT>";
char MacroFmt4242S[11] = " %-42.42s ";
char MacroTxtEraseAllMacros[18] = "Erase all Macros?";
char MacroFmtDeleteThSMacroS[21] = "Delete th%s Macro%s?";
char MacroTxtEse[4] = "ese";
unsigned char DeleteMacrosFlag = 105;
char MacroTxtS[2] = "s";
char MacroTxtEnterKeystrokeThat[29] = "Enter the keystroke that you";
char MacroTxtWantEditSpaceAbort[31] = "want to edit (SPACE to abort):";
char MacroTxtKeystrokeDialog[17] = "Keystroke dialog";
char MacroFmtSTextSendF1HelpCon[50] =
    "%s: Text to Send (F1=help, ^=control characters):";
char MacroTxtMacroText[11] = "Macro Text";
char MacroTxtEditMacroUseBefore[58] =
    "Edit the Macro (Use ^ before control characters;  eg, ^M)";
char MacroTxtRiptermKey[12] = "RIPTERM.KEY";
char MacroTxtSaveMacroSWhatFile[28] = "Save Macro(s) to what file?";
char MacroTxtNoSpacesAllowedFil[31] = "No Spaces allowed in filenames";
char MacroTxtInvalidFilename[17] = "Invalid filename";
char MacroTxtOverwriteExistingF[25] = "Overwrite existing file?";
char MacroTxtW[2] = "w";
char MacroFmtCannotOpenFileS[20] = "Cannot open file %s";
char MacroFmt08LxS[9] = "%08lX%s\n";
char MacroTxtErrorWritingFile[22] = "Error writing to file";
char MacroTxtErrorReadingFile[19] = "Error reading file";
char MacroTxtInvalidFileFormat[20] = "Invalid file format";
char MacroTxtLoadWhichMacroFile[23] = "Load which Macro file?";
char MacroTxtFileNotFound[16] = "File Not Found!";
char MacroTxtMacroDialog[13] = "Macro Dialog";
char MacroTxtShift[7] = "Shift-";
char MacroTxtCtrl[6] = "Ctrl-";
char MacroTxtAlt[5] = "Alt-";
char MacroFmtC[3] = "%c";
char MacroTxtNone[8] = "<NONE>";
