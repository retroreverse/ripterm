/* Keyboard macro editor. */

#include "RIPTYPES.H"

char MacroKeyNameBuf[80];  /* Referenced by MacroKeyName */
char MacroLineBuf[128];  /* Referenced by MacroLine */
extern char ButtonImagePart2[];  /* Button image part 2 */
extern char ButtonImagePart4[];  /* Button image part 4 */
extern char MacroLabel1[19];  /* Macro label 1 */
extern char MacroLabel2[9];  /* Macro label 2 */
extern char MacroTxtDelete[11];  /* Display text for delete */
extern char MacroTxtClear[11];  /* Display text for clear */
extern char MacroTxtSave[11];  /* Display text for save */
extern char MacroTxtLoad[11];  /* Display text for load */
extern char MacroTxtOk[11];  /* Display text for ok */
extern char MacroTxtCancel[11];  /* Display text for cancel */
char MacroTxtTL[4] = "t-L";  /* Display text for ShiftMarksDown */
int MacroTop = 0;  /* Used by ClearMacros and EditMacro */
int MacroHomeValue = 0;  /* Referenced by MacroHome */
char MacroBuf[4] = {0};  /* Shared by AllocMacroRows and FreeMacroRows */
char MacroBuf2[4] = {0};  /* Shared by AllocMacroRows and FreeMacroRows */
char MacroBuf3[4] = {0};  /* Shared by AllocMacroRows and FreeMacroRows */
char MacroBuf4[4] = {0};  /* Shared by AllocMacroRows and FreeMacroRows */
char MacroBuf5[4] = {0};  /* Shared by AllocMacroRows and FreeMacroRows */
int MacroTable[9] = {  /* Shared by DrawMacros and MacroDialog */
    213,24,0,0,0,0,0,0,0};
char far *MacroLabel1Ptr = (char far *)&MacroLabel1;  /* Shared by MacroText and SetMacroRow */
char MacroBuf6[6] = {0};  /* Macro buffer 6 */
StateButton MacroMarks = {  /* Used by CountMacros and DeleteMacros */
    { {0}, {0,0,-1} }, BUTTON(40, -173, 3)          /* Macro list */
};
char AllocMacroRowsBuf[10] = {0};  /* Referenced by AllocMacroRows */
StateButton MacroCtrl = {  /* Shared by ShiftMarksUp and ShiftMarksDown */
    TOGGLE, BUTTON(40, -157, 3)
};
ListRow AllocMacroRowsCtrl = {  /* Referenced by AllocMacroRows */
    0, { 0, 0, TOGGLE }, BUTTON(40, -141, 3)
};
ListRow AllocMacroRowsCtrl2 = {  /* Referenced by AllocMacroRows */
    0, { 0, 0, TOGGLE }, BUTTON(40, -125, 3)
};
ListRow AllocMacroRowsCtrl3 = {  /* Referenced by AllocMacroRows */
    0, { 0, 0, TOGGLE }, BUTTON(40, -109, 3)
};
char AllocMacroRowsBuf2[10] = {0};  /* Referenced by AllocMacroRows */
StateButton ShiftMarksUpCtrl = {  /* Referenced by ShiftMarksUp */
    TOGGLE, BUTTON(-125, -186, 0)                   /* Edit */
};
char far *MacroLabel2Ptr = (char far *)&MacroLabel2;  /* Macro label2 pointer */
LabelButton MacroCtrl2 = {  /* Macro ctrl 2 */
    LABEL(0, 0), BUTTON(-125, -164, 0)              /* Delete */
};
char far *MacroDeletePtr = (char far *)&MacroTxtDelete;  /* Macro delete pointer */
LabelButton MacroCtrl3 = {  /* Macro ctrl 3 */
    LABEL(0, 0), BUTTON(-125, -142, 0)              /* Clear */
};
char far *MacroClearPtr = (char far *)&MacroTxtClear;  /* Macro clear pointer */
LabelButton MacroCtrl4 = {  /* Macro ctrl 4 */
    LABEL(0, 0), BUTTON(-125, -120, 0)              /* Save */
};
char far *MacroSavePtr = (char far *)&MacroTxtSave;  /* Macro save pointer */
LabelButton MacroCtrl5 = {  /* Macro ctrl 5 */
    LABEL(0, 0), BUTTON(-125, -98, 0)               /* Load */
};
char far *MacroLoadPtr = (char far *)&MacroTxtLoad;  /* Macro load pointer */
LabelIcon MacroData = {  /* Macro data */
    LABEL(0, 0), { 417, 56, 0 }                     /* Up */
};
char far *MacroButtonImagePart4Ptr = (char far *)&ButtonImagePart4;  /* Macro button image part4 pointer */
ScrollIcon MacroCtrl6 = {  /* Macro ctrl 6 */
    0, { PICTURE(0), { 417, 120, 0 } }              /* Down */
};
char far *MacroButtonImagePart2Ptr = (char far *)&ButtonImagePart2;  /* Macro button image part2 pointer */
ScrollButton MacroData2 = {  /* Macro data 2 */
    0, PICTURE(0), BUTTON(125, -60, 0)              /* OK */
};
char far *MacroOkPtr = (char far *)&MacroTxtOk;  /* Macro ok pointer */
LabelButton MacroCtrl7 = {  /* Macro ctrl 7 */
    LABEL(0, 1), BUTTON(-240, -60, 0)               /* Cancel */
};
char far *MacroCancelPtr = (char far *)&MacroTxtCancel;  /* Macro cancel pointer */
ButtonStyle MacroCancelStyle = LABEL(0, 0);  /* Macro cancel style */
char MacroLabel1[19] = "RIPterm Macro Edito";  /* Macro label 1 */
unsigned char ReadMacrosFlag = 114;  /* Referenced by ReadMacros */
unsigned char MacroFlag = 0;  /* Used by ClearMacroRows and DeleteMacros */
char MacroLabel2[9] = "  ~E~DIT ";  /* Macro label 2 */
char MacroTxtBlank[2] = " ";  /* Display text for LoadMacros */
char MacroTxtDelete[11] = " ~D~ELETE ";  /* Display text for delete */
char MacroTxtClear[11] = " CLEA~R~  ";  /* Display text for clear */
char MacroTxtSave[11] = "  ~S~AVE  ";  /* Display text for save */
char MacroTxtLoad[11] = "  ~L~OAD  ";  /* Display text for load */
char MacroTxtOk[11] = "   ~O~K   ";  /* Display text for ok */
char MacroTxtCancel[11] = " ~C~ANCEL ";  /* Display text for cancel */
char MacroTxtNoNode[10] = "<NO-NODE>";  /* Display text for MacroLine */
char MacroTxtNoData[10] = "<NO-DATA>";  /* Display text for MacroLine */
char MacroFmtS[5] = "%s: ";  /* Format template for MacroLine */
char MacroTxtNoOutput[12] = "<NO-OUTPUT>";  /* Display text for MacroLine */
char MacroFmt4242S[11] = " %-42.42s ";  /* Format template for SetMacroRow */
char MacroTxtEraseAllMacros[18] = "Erase all Macros?";  /* Display text for ClearMacros */
char MacroFmtDeleteThSMacroS[21] = "Delete th%s Macro%s?";  /* Format template for DeleteMacros */
char MacroTxtEse[4] = "ese";  /* Display text for DeleteMacros */
unsigned char DeleteMacrosFlag = 105;  /* Referenced by DeleteMacros */
char MacroTxtS[2] = "s";  /* Display text for DeleteMacros */
char MacroTxtEnterKeystrokeThat[29] = "Enter the keystroke that you";  /* Display text for NewMacro */
char MacroTxtWantEditSpaceAbort[31] = "want to edit (SPACE to abort):";  /* Display text for NewMacro */
char MacroTxtKeystrokeDialog[17] = "Keystroke dialog";  /* Display text for NewMacro */
char MacroFmtSTextSendF1HelpCon[50] =  /* Format template for NewMacro */
    "%s: Text to Send (F1=help, ^=control characters):";
char MacroTxtMacroText[11] = "Macro Text";  /* Display text for EditMacro */
char MacroTxtEditMacroUseBefore[58] =  /* Display text for EditMacro */
    "Edit the Macro (Use ^ before control characters;  eg, ^M)";
char MacroTxtRiptermKey[12] = "RIPTERM.KEY";  /* Display text for LoadMacros */
char MacroTxtSaveMacroSWhatFile[28] = "Save Macro(s) to what file?";  /* Display text for SaveMacros */
char MacroTxtNoSpacesAllowedFil[31] = "No Spaces allowed in filenames";  /* Display text for LoadMacros */
char MacroTxtInvalidFilename[17] = "Invalid filename";  /* Display text for LoadMacros */
char MacroTxtOverwriteExistingF[25] = "Overwrite existing file?";  /* Display text for SaveMacros */
char MacroTxtW[2] = "w";  /* Display text for SaveMacros */
char MacroFmtCannotOpenFileS[20] = "Cannot open file %s";  /* Format template for ReadMacros */
char MacroFmt08LxS[9] = "%08lX%s\n";  /* Format template for SaveMacros */
char MacroTxtErrorWritingFile[22] = "Error writing to file";  /* Display text for SaveMacros */
char MacroTxtErrorReadingFile[19] = "Error reading file";  /* Display text for ReadMacros */
char MacroTxtInvalidFileFormat[20] = "Invalid file format";  /* Display text for ReadMacros */
char MacroTxtLoadWhichMacroFile[23] = "Load which Macro file?";  /* Display text for LoadMacros */
char MacroTxtFileNotFound[16] = "File Not Found!";  /* Display text for LoadMacros */
char MacroTxtMacroDialog[13] = "Macro Dialog";  /* Display text for MacroDialog */
char MacroTxtShift[7] = "Shift-";  /* Display text for MacroKeyName */
char MacroTxtCtrl[6] = "Ctrl-";  /* Display text for MacroKeyName */
char MacroTxtAlt[5] = "Alt-";  /* Display text for MacroKeyName */
char MacroFmtC[3] = "%c";  /* Format template for MacroKeyName */
char MacroTxtNone[8] = "<NONE>";  /* Display text for MacroKeyName */
