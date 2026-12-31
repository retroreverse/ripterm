/* Serial port setup. */

extern char PorteditTxtComPort1[17];  /* Display text for com port 1 */
extern char PorteditTxtComPort2[17];  /* Display text for com port 2 */
extern char PorteditTxtComPort3[17];  /* Display text for com port 3 */
extern char PorteditTxtComPort4[17];  /* Display text for com port 4 */
extern char PorteditTxtSave[17];  /* Display text for save */
extern char PorteditTxtExit[17];  /* Display text for exit */
extern char PorteditTxtInterrupt2[18];  /* Display text for interrupt 2 */
extern char PorteditTxtInterrupt3[18];  /* Display text for interrupt 3 */
extern char PorteditTxtInterrupt4[18];  /* Display text for interrupt 4 */
extern char PorteditTxtInterrupt5[18];  /* Display text for interrupt 5 */
extern char PorteditTxtInterrupt7[18];  /* Display text for interrupt 7 */
extern char PorteditTxtExit2[18];  /* Display text for exit 2 */
char far *PorteditComPort1Ptr = (char far *)&PorteditTxtComPort1;  /* Referenced by EditPorts */
char far *PorteditComPort2Ptr = (char far *)&PorteditTxtComPort2;  /* Portedit com port2 pointer */
char far *PorteditComPort3Ptr = (char far *)&PorteditTxtComPort3;  /* Portedit com port3 pointer */
char far *PorteditComPort4Ptr = (char far *)&PorteditTxtComPort4;  /* Portedit com port4 pointer */
char far *PorteditSavePtr = (char far *)&PorteditTxtSave;  /* Portedit save pointer */
char far *PorteditExitPtr = (char far *)&PorteditTxtExit;  /* Portedit exit pointer */
char far *PorteditInterrupt2Ptr = (char far *)&PorteditTxtInterrupt2;  /* Referenced by EditPorts */
char far *PorteditInterrupt3Ptr = (char far *)&PorteditTxtInterrupt3;  /* Portedit interrupt3 pointer */
char far *PorteditInterrupt4Ptr = (char far *)&PorteditTxtInterrupt4;  /* Portedit interrupt4 pointer */
char far *PorteditInterrupt5Ptr = (char far *)&PorteditTxtInterrupt5;  /* Portedit interrupt5 pointer */
char far *PorteditInterrupt7Ptr = (char far *)&PorteditTxtInterrupt7;  /* Portedit interrupt7 pointer */
char far *PorteditExit2Ptr = (char far *)&PorteditTxtExit2;  /* Portedit exit2 pointer */
int EditPortsTable[5] = {  /* Referenced by EditPorts */
    2,3,4,5,7};
int EditPortsTable2[16] = {  /* Referenced by EditPorts */
    0,0,0,1,2,3,0,4,4,4,4,1,2,3,4,4};
char PorteditTxtComPort1[17] = "  COM Port ~1~  ";  /* Display text for com port 1 */
char PorteditTxtComPort2[17] = "  COM Port ~2~  ";  /* Display text for com port 2 */
char PorteditTxtComPort3[17] = "  COM Port ~3~  ";  /* Display text for com port 3 */
char PorteditTxtComPort4[17] = "  COM Port ~4~  ";  /* Display text for com port 4 */
char PorteditTxtSave[17] = "  ~S~ave        ";  /* Display text for save */
char PorteditTxtExit[17] = "  ~E~xit        ";  /* Display text for exit */
char PorteditTxtInterrupt2[18] = "  Interrupt ~2~  ";  /* Display text for interrupt 2 */
char PorteditTxtInterrupt3[18] = "  Interrupt ~3~  ";  /* Display text for interrupt 3 */
char PorteditTxtInterrupt4[18] = "  Interrupt ~4~  ";  /* Display text for interrupt 4 */
char PorteditTxtInterrupt5[18] = "  Interrupt ~5~  ";  /* Display text for interrupt 5 */
char PorteditTxtInterrupt7[18] = "  Interrupt ~7~  ";  /* Display text for interrupt 7 */
char PorteditTxtExit2[18] = "  ~E~xit         ";  /* Display text for exit 2 */
char PorteditTxtComPorts[10] = "COM Ports";  /* Display text for EditPorts */
char PorteditFmtComDInterrupts[17] = "COM%d Interrupts";  /* Format template for EditPorts */
char PorteditFmtX[3] = "%X";  /* Format template for PortAddress */
char PorteditTxtEnterSerialPortIO[62] =  /* Display text for PortAddress */
    "Enter Serial Port I/O Address (e.g., 3F8=COM1, 2F8=COM2, etc)";
char PorteditTxtIllegalAddressVal[44] =  /* Display text for PortAddress */
    "Illegal Address Value.  Please try again...";
