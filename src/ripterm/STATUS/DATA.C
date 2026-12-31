/* Terminal status line. */

int StatusCovered = 0;
int StatusValue = 1;
int StatusVisible = 1;
int DrawStatusValue = 1;
char StatusImage[4] = {0};                  /* area under status line */
int SaveStatusValue = 0;
char StatusTxtHoldDownRightMouse[54] =
    "Hold down the Right Mouse Button for fast menu access";
char StatusTxtHangupModem[18] = "Hangup the modem?";
char StatusTxtNoModemHangup[20] = "No modem to hangup!";
char StatusTxtOnline[8] = " Online";
char StatusTxtOffline[8] = "Offline";
char StatusTxtLoading[8] = "Loading";
char StatusTxtF1Help[8] = "F1=help";
char StatusTxtF10Menu[9] = "F10=menu";
char StatusTxtPaused[9] = "-Paused-";
char PrinterFormat[10] = "--LPT%d--";
char StatusTxtRipscrip[9] = "RIPscrip";
char LineFormat[16] = "%ld\371%c%d%d %cDX";
char PortFormat[6] = "COM%d";
char VersionFormat[939] = "RIPterm %-7.7s";
