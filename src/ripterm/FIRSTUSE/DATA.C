/* First run serial and printer setup. */

char FirstuseFmtS[7] = "\n\r%s [";  /* Format template for AskNumber */
char FirstuseFmtLd[4] = "%ld";  /* Format template for AskNumber */
char FirstuseTxtMinus[2] = "-";  /* Display text for AskNumber */
char FirstuseTxtText[4] = "]: ";  /* Display text for AskNumber */
char AskNumberData[32] = "\n\rEnter a number from %ld to %ld";  /* Referenced by AskNumber */
char FirstuseTxtText2[3] = "\n\r";  /* Display text for FirstSetup */
char FirstuseTxtWelcomeRiptermOrd[71] =  /* Display text for FirstSetup */
    "Welcome to RIPterm.  In order to get your copy running as quickly as"
    "\n\r";
char FirstuseTxtPossibleWeNeedKno[75] =  /* Display text for FirstSetup */
    "possible, we need to know what 'port' your modem is connected to.  V"
    "alid\n\r";
char FirstuseTxtCommunicationPort[57] =  /* Display text for FirstSetup */
    "'communication' ports are 1 through 4 (COM1 - COM4).\n\r\n\r";
char FirstuseTxtIfYouWishAbortThi[65] =  /* Display text for FirstSetup */
    "If you wish to abort this setup and return to DOS, enter \"0\"\n\r\n"
    "\r";
char FirstuseTxtEnterModemPortOr[32] = "Enter modem port or \"0\" to exit";  /* Display text for FirstSetup */
char FirstuseTxtPleaseEnterSpeedY[72] =  /* Display text for FirstSetup */
    "\n\rPlease enter the speed of your modem as any of the following val"
    "ues\n\r";
char FirstuseTxt30012002400480096[79] =  /* Display text for FirstSetup */
    "300, 1200, 2400, 4800, 9600, 19200, 38400, 57600, 115200).  Enter 0 "
    "to exit.\n\r";
char FirstuseTxtEnterBaudRateOr[31] = "Enter Baud Rate or \"0\" to exit";  /* Display text for FirstSetup */
char FirstuseTxtInvalidBaudRate[23] = "\n\rInvalid Baud Rate!\n\r";  /* Display text for FirstSetup */
char FirstuseTxtSetupSaved[23] = "\n\r\n\rSetup Saved...\n\r\n\r";  /* Display text for FirstSetup */
char FirstuseTxtHitAnyKeyContinue[26] = "Hit any key to continue: ";  /* Display text for FirstSetup */
char FirstuseTxtRiptermAlsoAllows[77] =  /* Display text for SetupPrinter */
    "RIPterm also allows you to print things from within your scrollback "
    "buffer\n\r";
char FirstuseTxtAsWellAsSessionLo[74] =  /* Display text for SetupPrinter */
    "as well as session-logging to a printer and remote printer re-direct"
    "ion\n\r";
char FirstuseTxtUsingMarshallDudl[75] =  /* Display text for SetupPrinter */
    "using Marshall Dudley's Doorway (tm) mode.  In order to do this, RIP"
    "term\n\r";
char FirstuseTxtNeedsKnowWhatPort[78] =  /* Display text for SetupPrinter */
    "needs to know what port your printer is connected to.  Valid ports f"
    "or your\n\r";
char FirstuseTxtPrinterAreLpt1Thr[72] =  /* Display text for SetupPrinter */
    "printer are LPT1 through LPT3.  Please enter which port (if any) you"
    "r\n\r";
char FirstuseTxtPrinterConnectedI[73] =  /* Display text for SetupPrinter */
    "printer is connected to.  If you d\157 not have a printer, or d\157 "
    "not wish\n\r";
char FirstuseTxtHavePrinterServic[71] =  /* Display text for SetupPrinter */
    "to have printer services in RIPterm, enter a port value of zero (0)."
    "\n\r";
char FirstuseTxtEnterPrinterPortO[38] =  /* Display text for SetupPrinter */
    "Enter Printer Port # or \"0\" for none";
