/* Edit ports. */

extern char far *ComPort;
extern int PortNumber;
extern char PortIrqs[];
extern char LeaveDtr;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern char PorteditComPort1Ptr[];
extern char PorteditInterrupt2Ptr[];
extern char EditPortsTable[];
extern char EditPortsTable2[];
extern char PorteditTxtComPorts[];
extern char PorteditFmtComDInterrupts[];
extern int MaxY;
extern int MaxX;
extern int far memcmp();
extern int far movmem();
extern int far setviewport();
extern int far Carrier();
extern long far Format();
extern int far Choose();
extern int far SetPortMode();
extern int far ResetPortMode();
extern int far StartPort();

void far EditPorts(void)
{
    int i, pos;
    char buf[8];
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
