/* Paste image. */

extern long ClipImage;  /* Clip image shared across routines */
extern int ClipReady;  /* Clip ready shared across routines */
extern int far putimage();

/* Paste image. Calls putimage. */
int far PasteImage(long point, int mode)
{
    if (ClipReady) {
        putimage(point, ClipImage, mode);
    }
    return 1;
}
