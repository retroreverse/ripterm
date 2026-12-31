/* Update help. */

extern char AutorecvTxtRiptermHl2[];
extern char AutorecvTxtRiptermHlp[];
extern char AutorecvTxtNotEnoughMemoryOp[];
extern long HelpBuf;
extern int far unlink();
extern int far rename();
extern long far FindNoCase();
extern int far Message();
extern long far OpenHelp();
extern int far CloseHelp();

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
