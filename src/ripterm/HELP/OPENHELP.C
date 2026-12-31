/* Open help. */

extern char far *HelpFile;  /* Help file shared across routines */
extern int HelpOffsets;  /* Shared by OpenHelp and ReadHelp */
extern char HelpFmtCantOpenFileS[];  /* Format template for OpenHelp */
extern char HelpTxtCantReadHelpFile[];  /* Display text for OpenHelp */
extern int far open();
extern long far GetMemory();
extern int far CheckPath();
extern int far read();
extern int far Message();
extern int far ErrorBox();

/* Open help. Return HelpFile. */
long far OpenHelp(long path)
{
    if (!(HelpFile = (char far *)GetMemory(4))) {
        return 0L;
    }
    if (CheckPath(path)) {
        return 0L;
    }
    if (((*(int far *)HelpFile) = open(path, -32767)) == (-1)) {
        ErrorBox(HelpFmtCantOpenFileS, path);
        return 0L;
    }
    if ((read((*(int far *)HelpFile), HelpFile + 2, 2)) <= 0) {
        Message(-1, HelpTxtCantReadHelpFile);
        return 0L;
    }
    (*(int far *)(HelpFile + 2))--;
    HelpOffsets = -1;
    return HelpFile;
}
