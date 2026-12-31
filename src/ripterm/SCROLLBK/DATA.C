/* Scrollback viewer and output. */

char far *DrawHistoryPtr;  /* Referenced by DrawHistory */
int DrawHistoryValue;  /* Referenced by DrawHistory */
int DrawHistoryValue2;  /* Referenced by DrawHistory */
char far *DrawHistoryPtr2;  /* Referenced by DrawHistory */
int HistoryPosSeg;  /* Used by FindAgain and HistoryBottom */
int HistoryPos;  /* Used by DrawHistory and EarlierLine */
char HistoryRows[2] = "(";  /* Used by DrawHistory and EarlierLine */
int HistoryCols = 21;  /* Used by ClearHistoryView and DrawHistory */
char HistoryFile[4] = {0};  /* Used by CloseHistoryFile and OpenHistoryFile */
int PrintHistoryValue = 0;  /* Referenced by PrintHistory */
char ScrollbkFmt8080S[9] = "%-80.80s";  /* Format template for HistoryDown */
char ScrollbkTxtInvalidFilename[17] = "Invalid filename";  /* Display text for OpenHistoryFile */
char ScrollbkTxtW[3] = "w+";  /* Display text for OpenHistoryFile */
char ScrollbkFmtCannotOpenFileS[20] = "Cannot open file %s";  /* Format template for OpenHistoryFile */
char ScrollbkTxtErrorWritingFile[22] = "Error writing to file";  /* Display text for WriteHistoryChar */
char ScrollbkTxtSaveScreenWhatFil[26] = "Save screen to what file?";  /* Display text for SavePage */
char ScrollbkFmtScreenAddedFileS[24] = "Screen added to file %s";  /* Format template for SavePage */
char ScrollbkTxtSaveScrollbackWha[30] = "Save Scrollback to what file?";  /* Display text for SaveHistory */
char ScrollbkTxtSavingScrollbackB[25] = "Saving Scrollback Buffer";  /* Display text for SaveHistory */
char ScrollbkTxtOneMomentPlease[21] = "One Moment Please...";  /* Display text for PrintHistory */
char ScrollbkFmtScrollbackAddedFi[28] = "Scrollback added to file %s";  /* Format template for SaveHistory */
char ScrollbkTxtSearchWhatText[22] = "Search for what text?";  /* Display text for FindHistory */
char ScrollbkTxtTextNotFound[16] = "Text Not Found!";  /* Display text for FindAgain */
char ScrollbkTxtNoMoreOccurences[19] = "No More Occurences";  /* Display text for FindAgain */
char ScrollbkTxtPrintPageOrEntire[29] = "Print Page or entire Buffer?";  /* Display text for PrintHistory */
char ScrollbkTxtPage[9] = " ~P~AGE ";  /* Display text for PrintHistory */
char ScrollbkTxtBuffer[11] = " ~B~UFFER ";  /* Display text for PrintHistory */
char ScrollbkFmtPrintingScrollbac[56] =  /* Format template for PrintHistory */
    "Printing Scrollback %s on LPT%d.  Hit <ESC> to abort...";
char ScrollbkTxtBuffer2[7] = "BUFFER";  /* Display text for PrintHistory */
char ScrollbkTxtPage2[5] = "PAGE";  /* Display text for PrintHistory */
char ScrollbkFmtScrollbackLinesLd[35] = "Scrollback: LINES=%ld   BYTES=%ld";  /* Format template for HistoryInfo */
