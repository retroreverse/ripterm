/* Terminal menu commands. */

char CommaNumberBuf[104];  /* Referenced by CommaNumber */
int CommaNumberValue = 0;  /* Referenced by CommaNumber */
char CommandsTxtRiptermSav[13] = "RIPTERM?.SAV";  /* Display text for CleanTemp */
char CommandsTxtRipfieldSav[13] = "RIPFIELD.SAV";  /* Display text for CleanTemp */
char CommandsTxtScrapbufSav[13] = "SCRAPBUF.SAV";  /* Display text for CleanTemp */
char CommandsTxtRipclipBrd[12] = "RIPCLIP.BRD";  /* Display text for CleanTemp */
char CommandsTxtSetupInformationS[24] = "Setup Information Saved";  /* Display text for WriteSetup */
char CommandsFmtSErrorS[13] = "%s Error: %s";  /* Format template for TransferError */
char CommandsTxtReceive[8] = "Receive";  /* Display text for TransferError */
char CommandsTxtSend[5] = "Send";  /* Display text for TransferError */
char CommandsFmtLd[4] = "%ld";  /* Format template for CommaNumber */
char CommandsTxtPrinterPortNotSet[23] = "Printer Port not setup";  /* Display text for CheckPrinter */
char CommandsTxtNoPrinterSetupChe[40] =  /* Display text for CheckPrinter */
    "No Printer setup - check General Setup";
