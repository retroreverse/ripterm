/* Save clipboard. */

extern char far *ComPort;
extern long ClipImage;
extern int ClipReady;
extern char ClipWidth[];
extern char ClipHeight[];
extern char VarTxtRipclipBrd[];
extern char VarTxtCannotSaveClipBoar[];
extern char VarTxtErrorWritingClipBo[];
extern int far close();
extern int far open();
extern int far unlink();
extern int far write();
extern int far Message();

void far SaveClipboard(void)
{
    int value;

    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 1);
    if (!ClipReady) {
        unlink(VarTxtRipclipBrd);
    } else {
        if ((value = open(VarTxtRipclipBrd, -31998, 384)) == (-1)) {
            Message(-1, VarTxtCannotSaveClipBoar);
        } else {
            if ((write(value, ClipWidth, 2)) != 2 || (write(value, ClipHeight,
                2)) != 2 || (write(value, ClipImage, ClipReady)) !=
                ClipReady) {
                Message(-1, VarTxtErrorWritingClipBo);
            }
            close(value);
        }
    }
    ((int (far *)())(*(long far *)(ComPort + 106)))(ComPort, 0);
}
