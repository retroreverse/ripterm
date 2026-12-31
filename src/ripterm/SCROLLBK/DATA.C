/* Scrollback viewer and output. */

char far *DrawHistoryPtr;
int DrawHistoryValue;
int DrawHistoryValue2;
char far *DrawHistoryPtr2;
int HistoryPosSeg;
int HistoryPos;
char HistoryRows[2] = "(";
int HistoryCols = 21;
char HistoryFile[4] = {0};
int PrintHistoryValue = 0;
char ScrollbkFmt8080S[9] = "%-80.80s";
char ScrollbkTxtInvalidFilename[17] = "Invalid filename";
char ScrollbkTxtW[3] = "w+";
char ScrollbkFmtCannotOpenFileS[20] = "Cannot open file %s";
char ScrollbkTxtErrorWritingFile[22] = "Error writing to file";
char ScrollbkTxtSaveScreenWhatFil[26] = "Save screen to what file?";
char ScrollbkFmtScreenAddedFileS[24] = "Screen added to file %s";
char ScrollbkTxtSaveScrollbackWha[30] = "Save Scrollback to what file?";
char ScrollbkTxtSavingScrollbackB[25] = "Saving Scrollback Buffer";
char ScrollbkTxtOneMomentPlease[21] = "One Moment Please...";
char ScrollbkFmtScrollbackAddedFi[28] = "Scrollback added to file %s";
char ScrollbkTxtSearchWhatText[22] = "Search for what text?";
char ScrollbkTxtTextNotFound[16] = "Text Not Found!";
char ScrollbkTxtNoMoreOccurences[19] = "No More Occurences";
char ScrollbkTxtPrintPageOrEntire[29] = "Print Page or entire Buffer?";
char ScrollbkTxtPage[9] = " ~P~AGE ";
char ScrollbkTxtBuffer[11] = " ~B~UFFER ";
char ScrollbkFmtPrintingScrollbac[56] =
    "Printing Scrollback %s on LPT%d.  Hit <ESC> to abort...";
char ScrollbkTxtBuffer2[7] = "BUFFER";
char ScrollbkTxtPage2[5] = "PAGE";
char ScrollbkFmtScrollbackLinesLd[35] = "Scrollback: LINES=%ld   BYTES=%ld";
