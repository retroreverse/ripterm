/* Transfer display and path handling. */

char OpenUploadBuf[128];  /* Referenced by OpenUpload */
char UniqueNameBuf[128];  /* Referenced by UniqueName */
int ProgressBarTable[2] = {  /* Referenced by ProgressBar */
    0,17096};
char XferwinFmtLd[4] = "%ld";  /* Format template for ShowNumber */
char XferwinFmt02D22D[11] = "%02d:%2.2d";  /* Format template for ShowRate */
char XferwinFmt02D02D22D[16] = "%02d:%02d:%2.2d";  /* Format template for ShowRate */
char XferwinFmt3939S[9] = "%-39.39s";  /* Format template for XferMessage */
char XferwinFmtS[3] = "%s";  /* Format template for XferStatus */
char XferwinTxtBlank[2] = " ";  /* Display text for JoinPath */
char XferwinFmtD[3] = "%d";  /* Format template for UpdateXfer */
char XferwinFmtSS[5] = "%s%s";  /* Format template for OpenDownload */
char XferwinTxtRiptermHlp[12] = "RIPTERM.HLP";  /* Display text for OpenDownload */
char XferwinTxtRiptermHl2[12] = "RIPTERM.HL2";  /* Display text for OpenDownload */
char XferwinTxtW[2] = "w";  /* Display text for OpenDownload */
char XferwinTxtText[2] = "a";  /* Display text for OpenDownload */
char XferwinFmtWorkingS[17] = "Working (%s) ...";  /* Format template for Working */
char XferwinTxtWorking[12] = "Working ...";  /* Display text for Working */
char XferwinFmt03D[6] = ".%03d";  /* Format template for UniqueName */
