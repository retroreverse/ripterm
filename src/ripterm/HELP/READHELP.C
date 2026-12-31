/* Read help. */

extern long HostBuffer;
extern char far *HelpFile;
extern int HelpOffsets;
extern char HelpFmtMessageDOutRange[];
extern char HelpFmtCantReadMessageD[];
extern char HelpFmtCantReadIndexD[];
extern long far lseek();
extern int far read();
extern int far Message();

long far ReadHelp(int topic)
{
    char buf[8];

    if (topic < 0 || (*(int far *)(HelpFile + 2)) <= topic) {
        Message(-1, HelpFmtMessageDOutRange, topic);
        return 0L;
    }
    if ((lseek((*(int far *)HelpFile), ((((long)topic) << 2) + 2L), 0)) !=
        (-1L)) {
        if ((read((*(int far *)HelpFile), buf, 8)) <= 0) {
            Message(-1, HelpFmtCantReadIndexD, topic);
            return 0L;
        }
        if ((lseek((*(int far *)HelpFile), (*(long *)buf), 0)) != (-1L) &&
            (read((*(int far *)HelpFile), HostBuffer, (*(int *)(buf + 4)) -
            (*(int *)buf))) > 0) {
            goto resume;
        }
    }
    Message(-1, HelpFmtCantReadMessageD, topic);
    return 0L;
resume:;
    HelpOffsets = topic;
    return HostBuffer;
}
