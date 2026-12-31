/* Update help. */

extern char AutorecvTxtRiptermHl2[];  /* Display text for ReceivedFile */
extern char AutorecvTxtRiptermHlp[];  /* Display text for UpdateHelp */
extern char AutorecvTxtNotEnoughMemoryOp[];  /* Display text for UpdateHelp */
extern long HelpBuf;  /* Working buffer used by UpdateHelp */
extern int far unlink();
extern int far rename();
extern long far FindNoCase();
extern int far Message();
extern long far OpenHelp();
extern int far CloseHelp();

/* Update help. Uses FindNoCase and Message. */
void far UpdateHelp(long data)
{
    if (FindNoCase(data, AutorecvTxtRiptermHl2) && HelpBuf) {
        CloseHelp(HelpBuf);
        HelpBuf = 0L;
        unlink(AutorecvTxtRiptermHlp);
        rename(AutorecvTxtRiptermHl2, AutorecvTxtRiptermHlp);
        if (!(HelpBuf = OpenHelp(AutorecvTxtRiptermHlp))) {
            Message(-1, AutorecvTxtNotEnoughMemoryOp);
        }
    }
}
