/* RIP variables and host commands. */

char VarBuf[25];  /* Shared by NextToken and ParseVar */
char VarBuf2[20];  /* Shared by NextToken and ParseVar */
char VarBuf3[13];  /* Shared by PopWindow and PushWindow */
int PushWindowValue;  /* Referenced by PushWindow */
char PushWindowBuf[54];  /* Referenced by PushWindow */
int PushWindowValue2;  /* Referenced by PushWindow */
int PushWindowValue3;  /* Referenced by PushWindow */
int VarValue;  /* Shared by PopWindow and PushWindow */
char ExpandVarBuf[256];  /* Referenced by ExpandVar */
int VarValue2 = 0;  /* Shared by NextToken and ParseVar */
int VarValue3 = 0;  /* Shared by PopWindow and PushWindow */
char AssignFieldData[5] = "$OFF$";  /* Referenced by AssignField */
unsigned char VarFlag5 = 0;  /* Used by AskValue and ExpandVar */
char VarTxtPleaseEnter[19] = "Please enter: \"%s\"";  /* Display text for AskValue */
char VarTxtQuery[2] = "?";  /* Display text for AskValue */
char VarTxtPleaseEnterValue[22] = "Please enter a value!";  /* Display text for AskValue */
char VarTxtErrorWritingTempFi[27] = "Error writing to temp file";  /* Display text for SaveWindow */
char SaveWindowData[35] = "Error writing to temp file.  Count=";  /* Referenced by SaveWindow */
char DateFmtd[3] = "%d";  /* Format template for ExpandVar */
char VarTxtErrorReadingWindow[36] = "Error reading Window from temp-file";  /* Display text for LoadWindow */
char VarTxtUnableDetermineCli[31] = "Unable to determine clip sizes";  /* Display text for PushWindow */
char VarTxtRipclipBrd[12] = "RIPCLIP.BRD";  /* Display text for LoadClipboard */
char VarTxtCannotSaveClipBoar[23] = "Cannot save Clip Board";  /* Display text for SaveClipboard */
char VarTxtErrorWritingClipBo[25] = "Error writing Clip Board";  /* Display text for SaveClipboard */
char VarTxtErrorRestoringClip[27] = "Error restoring clip board";  /* Display text for LoadClipboard */
char VarFmtCannotLoadFontD[21] = "Cannot load Font #%d";  /* Format template for RestoreTextState */
char VarTxtCannotLoadDefaultS[32] = "Cannot load Default System Font";  /* Display text for RestoreTextState */
char VarTxtEnterData[23] = "Enter data for \"%s\"...";  /* Display text for ExpandVar */
char VarTxtNone[7] = "<NONE>";  /* Display text for ExpandVar */
int ExpandVarTable[3] = {  /* Referenced by ExpandVar */
    27941,9519,12132};
char DateFmty[3] = "%y";  /* Format template for ExpandVar */
int ExpandVarTable2[3] = {  /* Referenced by ExpandVar */
    18469,9530,14925};
char DateFmtS[3] = "%S";  /* Format template for ExpandVar */
char VarTxtRipscrip015410[15] = "RIPSCRIP015410";  /* Display text for ExpandVar */
char DateFmts2[3] = "%s";  /* Format template for ExpandVar */
char VarTxtYes[4] = "YES";  /* Display text for ExpandVar */
char VarTxtNo[3] = "NO";  /* Display text for ExpandVar */
char VarFmt02D[5] = "%02d";  /* Format template for ExpandVar */
char VarFmt04D[5] = "%04d";  /* Format template for ExpandVar */
int ExpandVarTable3[2] = {  /* Referenced by ExpandVar */
    25381,25381};
char DateFmtc[3] = "%c";  /* Format template for ExpandVar */
char VarFmt02D02DCCC[17] = "%02d:%02d:%c%c%c";  /* Format template for ExpandVar */
char VarFmt04D04DCCC[17] = "%04d:%04d:%c%c%c";  /* Format template for ExpandVar */
char DateFmtA[3] = "%A";  /* Format template for ExpandVar */
char VarFmt02D02D[10] = "%02d:%02d";  /* Format template for ExpandVar */
char VarFmt04D04D[10] = "%04d:%04d";  /* Format template for ExpandVar */
char DateFmta2[3] = "%a";  /* Format template for ExpandVar */
char DateFmtB[3] = "%B";  /* Format template for ExpandVar */
char DateFmtH[3] = "%H";  /* Format template for ExpandVar */
char DateFmtI[3] = "%I";  /* Format template for ExpandVar */
char DateFmtj[3] = "%j";  /* Format template for ExpandVar */
char DateFmtm[3] = "%m";  /* Format template for ExpandVar */
char DateFmtM2[3] = "%M";  /* Format template for ExpandVar */
char DateFmtp[3] = "%p";  /* Format template for ExpandVar */
char DateFmtU[3] = "%U";  /* Format template for ExpandVar */
char DateFmtw[3] = "%w";  /* Format template for ExpandVar */
char DateFmtW2[3] = "%W";  /* Format template for ExpandVar */
char DateFmtY2[3] = "%Y";  /* Format template for ExpandVar */
char DateFmtZ[3] = "%Z";  /* Format template for ExpandVar */
char VarTxtNone2[5] = "NONE";  /* Display text for ExpandVar */
char VarTxtRiptermSav[12] = "RIPTERM.SAV";  /* Display text for ExpandVar */
char VarFmtRiptermCSav[14] = "RIPTERM%c.SAV";  /* Format template for ExpandVar */
char VarFmtS[6] = "$%s$";  /* Format template for ExpandVar */
