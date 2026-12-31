/* DOS shell and graphics restart. */

unsigned char DosShellFlag = 0;  /* Referenced by DosShell */
char ShellTxtRipshell[13] = "RIPSHELL.$$$";  /* Display text for RunProgram */
char ShellTxtUnableOpenGraphics[29] = "Unable to open graphics mode";  /* Display text for RunProgram */
char ShellTxtCouldntFindCommand[26] = "Couldn't Find COMMAND.COM";  /* Display text for RunProgram */
char ShellTxtCouldntFindAnIret[22] = "Couldn't find an IRET";  /* Display text for RunProgram */
char ShellTxtInterruptBadPlace[23] = "Interrupt in bad place";  /* Display text for RunProgram */
char ShellTxtTriedSaveTooManyIn[34] = "Tried to save too many interrupts";  /* Display text for RunProgram */
char ShellTxtRequestedMemoryUna[29] = "Requested Memory unavailable";  /* Display text for RunProgram */
char ShellTxtFailedExecingComma[28] = "Failed exec'ing COMMAND.COM";  /* Display text for RunProgram */
char ShellTxtTempFileGone[16] = "TEMP file gone!";  /* Display text for RunProgram */
char ShellTxtCantCreateSaveFile[23] = "Can't create save file";  /* Display text for RunProgram */
char ShellTxtUnknownError[16] = "<UNKNOWN ERROR>";  /* Display text for RunProgram */
char ShellFmtS[4] = "%s";  /* Format template for RunProgram */
