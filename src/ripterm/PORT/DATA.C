/* Port list and default driver entries. */

char BadPortError[112];
int BadPortNo;
char BadPort[8];
int PortList = 0;
int PortListSeg = 0;
int PortCleanup = 0;
char PortTxtPortDumpNotSupport[42] =
    "\nPort dump not supported for this driver\n";
