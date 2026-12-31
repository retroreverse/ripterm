/* Terminal status line. */

int StatusCovered = 0;  /* Used by CoverStatus and DrawStatus */
int StatusValue = 1;  /* Used by CoverStatus and DrawStatus */
int StatusVisible = 1;  /* Used by DoEscape and EraseScreen */
int DrawStatusValue = 1;  /* Referenced by DrawStatus */
char StatusImage[4] = {0};                  /* area under status line */
int SaveStatusValue = 0;  /* Referenced by SaveStatus */
char StatusTxtHoldDownRightMouse[54] =  /* Display text for StatusClick */
    "Hold down the Right Mouse Button for fast menu access";
char StatusTxtHangupModem[18] = "Hangup the modem?";  /* Display text for StatusClick */
char StatusTxtNoModemHangup[20] = "No modem to hangup!";  /* Display text for StatusClick */
char StatusTxtOnline[8] = " Online";  /* Display text for LinkStatus */
char StatusTxtOffline[8] = "Offline";  /* Display text for LinkStatus */
char StatusTxtLoading[8] = "Loading";  /* Display text for LinkStatus */
char StatusTxtF1Help[8] = "F1=help";  /* Display text for StatusText */
char StatusTxtF10Menu[9] = "F10=menu";  /* Display text for StatusText */
char StatusTxtPaused[9] = "-Paused-";  /* Display text for StatusText */
char PrinterFormat[10] = "--LPT%d--";  /* Referenced by StatusText */
char StatusTxtRipscrip[9] = "RIPscrip";  /* Display text for StatusText */
char LineFormat[16] = "%ld\371%c%d%d %cDX";  /* Referenced by StatusText */
char PortFormat[6] = "COM%d";  /* Referenced by StatusText */
char VersionFormat[939] = "RIPterm %-7.7s";  /* Referenced by StatusText */
