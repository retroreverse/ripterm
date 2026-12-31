/* Terminal mode switches. */

char AnsiMessage[20] = "ANSI Commands are %s";  /* Referenced by ToggleAnsi */
unsigned char ToggleDoorwayFlag = 0;  /* Referenced by ToggleDoorway */
char SwitchesTxtDisabled[9] = "Disabled";  /* Display text for ToggleAnsi */
char SwitchesTxtEnabled[8] = "Enabled";  /* Display text for ToggleAnsi */
char SwitchesFmtRipscripCommandsA[25] = "RIPscrip Commands are %s";  /* Format template for ToggleRip */
char SwitchesFmtDoorwayModeNowSac[26] = "Doorway mode now %sactive";  /* Format template for ToggleDoorway */
char SwitchesTxtText[3] = "in";  /* Display text for ToggleDoorway */
char SwitchesFmtSessionLoggingPri[34] = "Session logging to printer now %s";  /* Format template for TogglePrinter */
char SwitchesTxtEnabled2[8] = "enabled";  /* Display text for TogglePrinter */
char SwitchesTxtDisabled2[10] = "disabled";  /* Display text for TogglePrinter */
