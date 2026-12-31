/* Restore the port on return from a DOS shell. */

extern char OnlineStart;
extern char ModemInit[];
extern char UseModem;
extern char ComsetupTxtNowResumingYourPr[];
extern char ComsetupTxtOnlineSession[];
extern char ComsetupTxtNowInitializingMo[];
extern char ComsetupTxtOneMoment[];
extern int far sleep();
extern int far SendControl();
extern int far Carrier();
extern long far FoldReply();
extern long far Notice();
extern int far CloseWindow();

int far StartPort() { }

int far ReopenPort(void)
{
    long window;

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
