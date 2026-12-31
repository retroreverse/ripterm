/* Port list and default driver entries. */

char BadPortError[112];  /* Referenced by ErrorPort */
int BadPortNo;  /* Referenced by ErrorPort */
char BadPort[8];  /* Referenced by ErrorPort */
int PortList = 0;  /* Used by ClosePorts and LinkPort */
int PortListSeg = 0;  /* Referenced by LinkPort */
int PortCleanup = 0;  /* Referenced by LinkPort */
char PortTxtPortDumpNotSupport[42] =  /* Display text for NoDump */
    "\nPort dump not supported for this driver\n";
