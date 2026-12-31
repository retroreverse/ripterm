/* Restore the port on return from a DOS shell. */

extern char OnlineStart;  /* Online start shared across routines */
extern char ModemInit[];  /* Modem initialize shared across routines */
extern char UseModem;  /* Use modem shared across routines */
extern char ComsetupTxtNowResumingYourPr[];  /* Display text for ReopenPort */
extern char ComsetupTxtOnlineSession[];  /* Display text for ReopenPort */
extern char ComsetupTxtNowInitializingMo[];  /* Display text for ReopenPort */
extern char ComsetupTxtOneMoment[];  /* Display text for ReopenPort */
extern int far sleep();
extern int far SendControl();
extern int far Carrier();
extern long far FoldReply();
extern long far Notice();
extern int far CloseWindow();

/* Local call target for BCC. The object joiner resolves StartPort in its own module. */
int far StartPort() { }

/* Restore the port on return from a DOS shell. Uses StartPort and CloseWindow. */
int far ReopenPort(void)
{
    long window;  /* Result from Notice */

    if (StartPort()) {
        if (!OnlineStart) {
            if (UseModem) {
                if (Carrier()) {
                    if (window = Notice(7, 7, 0, 0, 163, 139,
                        ComsetupTxtNowResumingYourPr,
                            ComsetupTxtOnlineSession))
                        goto pause;
                    goto ready;
                } else {
                    if (!(window = Notice(7, 7, 0, 1, 163, 139,
                        ComsetupTxtNowInitializingMo, ComsetupTxtOneMoment))) {
                        SendControl(FoldReply(ModemInit));
                        goto ready;
                    }
                    SendControl(FoldReply(ModemInit));
                }
pause:
                sleep(2);
                CloseWindow(window);
            }
        }
ready:
        return 1;
    }
    return 0;
}
