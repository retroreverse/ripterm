/* Paste image. */

extern long ClipImage;
extern int ClipReady;
extern int far putimage();

int far PasteImage(long point, int mode)
{
    if (ClipReady) {
        putimage(point, ClipImage, mode);
    }
    return 1;
}
