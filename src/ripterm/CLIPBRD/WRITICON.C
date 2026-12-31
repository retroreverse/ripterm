/* Write icon. */

extern char far *ComPort;  /* Com port shared across routines */
extern long ClipImage;  /* Clip image shared across routines */
extern int ClipReady;  /* Clip ready shared across routines */
extern char WriteIconFlag[];  /* Referenced by WriteIcon */
extern char ClipbrdTxtIcn[];  /* Display text for WriteIcon */
extern char ClipbrdFmtCannotCreateFileS[];  /* Format template for WriteIcon */
extern char ClipbrdTxtErrorWritingFile[];  /* Display text for WriteIcon */
extern int far close();
extern int far open();
extern int far unlink();
extern int far strcpy();
extern int far strupr();
extern int far Thump();
extern int far CheckPath();
extern long far IconPath();
extern int far DefaultExt();
extern int far write();
extern int far Message();

/* Write icon. Uses DefaultExt and Message. */
int far WriteIcon(char far *path)
{
    int value, pos;  /* Local copy of ClipReady, Result from open */
    int result;  /* Value returned to the caller */
    char buf[128];  /* Passed to strcpy */

    result = 0;
    if (!path || !(*(signed char far *)path) || !ClipReady) {
        return 0;
    }
    strcpy(buf, path);
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 1);
    DefaultExt(buf, WriteIconFlag, ClipbrdTxtIcn);
    strupr(buf);
    path = (char far *)IconPath(buf);
    value = ClipReady;
    if (CheckPath(path)) {
        Thump();
    } else {
        if ((pos = open(path, -31998, 384)) == (-1)) {
            Message(-1, ClipbrdFmtCannotCreateFileS, path);
        } else {
            if ((write(pos, ClipImage, value)) != value) {
                close(pos);
                Message(-1, ClipbrdTxtErrorWritingFile);
                unlink(path);
            } else {
                close(pos);
                result = 1;
            }
        }
    }
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
    return result;
}
