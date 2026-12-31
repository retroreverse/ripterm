/* Edit ports. */

extern char far *ComPort;  /* Com port shared across routines */
extern int PortNumber;  /* Port number shared across routines */
extern char PortIrqs[];  /* Referenced by EditPorts */
extern char LeaveDtr;  /* Leave DTR shared across routines */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern char PorteditComPort1Ptr[];  /* Referenced by EditPorts */
extern char PorteditInterrupt2Ptr[];  /* Referenced by EditPorts */
extern char EditPortsTable[];  /* Referenced by EditPorts */
extern char EditPortsTable2[];  /* Referenced by EditPorts */
extern char PorteditTxtComPorts[];  /* Display text for EditPorts */
extern char PorteditFmtComDInterrupts[];  /* Format template for EditPorts */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far memcmp();
extern int far movmem();
extern int far setviewport();
extern int far Carrier();
extern long far Format();
extern int far Choose();
extern int far SetPortMode();
extern int far ResetPortMode();
extern int far StartPort();

/* Edit ports. Uses Choose and StartPort. */
void far EditPorts(void)
{
    int i, pos;  /* Result from Choose */
    char buf[8];  /* Passed to memcmp */
    int temp;

    i = PortNumber;
    i--;
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    movmem(PortIrqs, buf, 8);
    while (i < 4) {
        i = Choose(200, 100, 6, PorteditComPort1Ptr, PorteditTxtComPorts, i,
            -1);
        if (i < 0) {
            break;
        }
        if (i < 4) {
            temp = (*(int *)&EditPortsTable2[(*(int *)&buf[i << 1]) << 1]);
            pos = Choose(240, 130, 6, PorteditInterrupt2Ptr,
                Format(PorteditFmtComDInterrupts, i + 1), temp, -1);
            if (pos < 0) {
                break;
            }
            if (pos < 5) {
                (*(int *)&buf[i << 1]) = (*(int *)&EditPortsTable[pos << 1]);
            }
        } else {
            if (i == 4) {
                if (!(memcmp(buf, PortIrqs, 8))) {
                    break;
                }
                if (Carrier()) {
                    if (LeaveDtr != 0) {
                        ResetPortMode();
                    } else {
                        SetPortMode();
                    }
                }
                ((int (far *)())(*(long far *)(ComPort + 30)))(ComPort);
                movmem(buf, PortIrqs, 8);
                StartPort();
                break;
            }
            if (i == 5) {
                break;
            }
        }
    }
}
