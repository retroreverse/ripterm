/* Mouse driver coordinates. */

char PointerY[10];  /* Referenced by ReadMouse */
int PointerX;  /* Referenced by ReadMouse */
int MouseButtons;  /* Referenced by ReadMouse */
int MouseRegs;  /* Referenced by ReadMouse */
char AsciiCode[14];                         /* low half of the BIOS key */
int ScanCode;                               /* high half of the BIOS key */
