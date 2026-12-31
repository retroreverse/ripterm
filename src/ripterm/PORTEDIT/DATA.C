/* Serial port setup. */

extern char PorteditTxtComPort1[17];
extern char PorteditTxtComPort2[17];
extern char PorteditTxtComPort3[17];
extern char PorteditTxtComPort4[17];
extern char PorteditTxtSave[17];
extern char PorteditTxtExit[17];
extern char PorteditTxtInterrupt2[18];
extern char PorteditTxtInterrupt3[18];
extern char PorteditTxtInterrupt4[18];
extern char PorteditTxtInterrupt5[18];
extern char PorteditTxtInterrupt7[18];
extern char PorteditTxtExit2[18];
char far *PorteditComPort1Ptr = (char far *)&PorteditTxtComPort1;
char far *PorteditComPort2Ptr = (char far *)&PorteditTxtComPort2;
char far *PorteditComPort3Ptr = (char far *)&PorteditTxtComPort3;
char far *PorteditComPort4Ptr = (char far *)&PorteditTxtComPort4;
char far *PorteditSavePtr = (char far *)&PorteditTxtSave;
char far *PorteditExitPtr = (char far *)&PorteditTxtExit;
char far *PorteditInterrupt2Ptr = (char far *)&PorteditTxtInterrupt2;
char far *PorteditInterrupt3Ptr = (char far *)&PorteditTxtInterrupt3;
char far *PorteditInterrupt4Ptr = (char far *)&PorteditTxtInterrupt4;
char far *PorteditInterrupt5Ptr = (char far *)&PorteditTxtInterrupt5;
char far *PorteditInterrupt7Ptr = (char far *)&PorteditTxtInterrupt7;
char far *PorteditExit2Ptr = (char far *)&PorteditTxtExit2;
int EditPortsTable[5] = {
    2,3,4,5,7};
int EditPortsTable2[16] = {
    0,0,0,1,2,3,0,4,4,4,4,1,2,3,4,4};
char PorteditTxtComPort1[17] = "  COM Port ~1~  ";
char PorteditTxtComPort2[17] = "  COM Port ~2~  ";
char PorteditTxtComPort3[17] = "  COM Port ~3~  ";
char PorteditTxtComPort4[17] = "  COM Port ~4~  ";
char PorteditTxtSave[17] = "  ~S~ave        ";
char PorteditTxtExit[17] = "  ~E~xit        ";
char PorteditTxtInterrupt2[18] = "  Interrupt ~2~  ";
char PorteditTxtInterrupt3[18] = "  Interrupt ~3~  ";
char PorteditTxtInterrupt4[18] = "  Interrupt ~4~  ";
char PorteditTxtInterrupt5[18] = "  Interrupt ~5~  ";
char PorteditTxtInterrupt7[18] = "  Interrupt ~7~  ";
char PorteditTxtExit2[18] = "  ~E~xit         ";
char PorteditTxtComPorts[10] = "COM Ports";
char PorteditFmtComDInterrupts[17] = "COM%d Interrupts";
char PorteditFmtX[3] = "%X";
char PorteditTxtEnterSerialPortIO[62] =
    "Enter Serial Port I/O Address (e.g., 3F8=COM1, 2F8=COM2, etc)";
char PorteditTxtIllegalAddressVal[44] =
    "Illegal Address Value.  Please try again...";
