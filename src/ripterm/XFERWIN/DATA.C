/* Transfer display and path handling. */

char OpenUploadBuf[128];
char UniqueNameBuf[128];
int ProgressBarTable[2] = {
    0,17096};
char XferwinFmtLd[4] = "%ld";
char XferwinFmt02D22D[11] = "%02d:%2.2d";
char XferwinFmt02D02D22D[16] = "%02d:%02d:%2.2d";
char XferwinFmt3939S[9] = "%-39.39s";
char XferwinFmtS[3] = "%s";
char XferwinTxtBlank[2] = " ";
char XferwinFmtD[3] = "%d";
char XferwinFmtSS[5] = "%s%s";
char XferwinTxtRiptermHlp[12] = "RIPTERM.HLP";
char XferwinTxtRiptermHl2[12] = "RIPTERM.HL2";
char XferwinTxtW[2] = "w";
char XferwinTxtText[2] = "a";
char XferwinFmtWorkingS[17] = "Working (%s) ...";
char XferwinTxtWorking[12] = "Working ...";
char XferwinFmt03D[6] = ".%03d";
