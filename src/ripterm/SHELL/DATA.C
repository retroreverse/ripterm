/* DOS shell and graphics restart. */

unsigned char DosShellFlag = 0;
char ShellTxtRipshell[13] = "RIPSHELL.$$$";
char ShellTxtUnableOpenGraphics[29] = "Unable to open graphics mode";
char ShellTxtCouldntFindCommand[26] = "Couldn't Find COMMAND.COM";
char ShellTxtCouldntFindAnIret[22] = "Couldn't find an IRET";
char ShellTxtInterruptBadPlace[23] = "Interrupt in bad place";
char ShellTxtTriedSaveTooManyIn[34] = "Tried to save too many interrupts";
char ShellTxtRequestedMemoryUna[29] = "Requested Memory unavailable";
char ShellTxtFailedExecingComma[28] = "Failed exec'ing COMMAND.COM";
char ShellTxtTempFileGone[16] = "TEMP file gone!";
char ShellTxtCantCreateSaveFile[23] = "Can't create save file";
char ShellTxtUnknownError[16] = "<UNKNOWN ERROR>";
char ShellFmtS[4] = "%s";
