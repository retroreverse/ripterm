/* Ask exit. */

extern char far *ComPort;
extern char ResetString[];
extern char UseModem;
extern int PhoneEdValue;
extern char ExitTxtExitDos[];
extern char ExitTxtHangupModem[];
extern int far SendControl();
extern int far Carrier();
extern long far FoldReply();
extern int far YesNo();
extern int far HangUp();
extern int far ResetPortMode();

int far EndGraphics() { }

void far AskExit(void)
{
    int value, pos;

    value = (Carrier() && UseModem != 0);
    pos = YesNo(75, 40, ExitTxtExitDos, (value != 0), 348);
    if (pos != (-1) && pos == 1) {
        if (value && UseModem != 0) {
            pos = YesNo(75, 40, ExitTxtHangupModem, 0, 349);
            if (pos == (-1)) {
                return;
            }
            if (pos == 1) {
                HangUp();
                SendControl(FoldReply(ResetString));
                ResetPortMode();
                ((int (far *)())(*(long far *)(ComPort + 50)))(ComPort, 0);
                PhoneEdValue = 1;
            }
        }
        EndGraphics(0);
    }
}
