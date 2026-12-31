/* Ask exit. */

extern char far *ComPort;  /* Com port shared across routines */
extern char ResetString[];  /* Reset string shared across routines */
extern char UseModem;  /* Use modem shared across routines */
extern int PhoneEdValue;  /* Phone ed value shared across routines */
extern char ExitTxtExitDos[];  /* Display text for AskExit */
extern char ExitTxtHangupModem[];  /* Display text for AskExit */
extern int far SendControl();
extern int far Carrier();
extern long far FoldReply();
extern int far YesNo();
extern int far HangUp();
extern int far ResetPortMode();

/* Local call target for BCC. The object joiner resolves EndGraphics in its own module. */
int far EndGraphics() { }

/* Ask exit. Uses Carrier and EndGraphics. */
void far AskExit(void)
{
    int value, pos;  /* Result from YesNo */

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
