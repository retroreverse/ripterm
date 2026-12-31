/* Save clipboard. */

extern char far *ComPort;  /* Com port shared across routines */
extern long ClipImage;  /* Clip image shared across routines */
extern int ClipReady;  /* Clip ready shared across routines */
extern char ClipWidth[];  /* Clip width shared across routines */
extern char ClipHeight[];  /* Clip height shared across routines */
extern char VarTxtRipclipBrd[];  /* Display text for LoadClipboard */
extern char VarTxtCannotSaveClipBoar[];  /* Display text for SaveClipboard */
extern char VarTxtErrorWritingClipBo[];  /* Display text for SaveClipboard */
extern int far close();
extern int far open();
extern int far unlink();
extern int far write();
extern int far Message();

/* Save clipboard. Calls Message. */
void far SaveClipboard(void)
{
    int value;  /* Result from open */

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
