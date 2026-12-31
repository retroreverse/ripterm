/* Save the selected rectangle on the clipboard. */

extern long ClipImage;  /* Clip image shared across routines */
extern char CopyImageFlag;  /* Referenced by CopyImage */
extern int GraphLeft;  /* Graph left shared across routines */
extern int GraphTop;  /* Graph top shared across routines */
extern int ClipReady;  /* Clip ready shared across routines */
extern int ClipWidth;  /* Clip width shared across routines */
extern int ClipHeight;  /* Clip height shared across routines */
extern char ClipbrdTxtImageTooLarge[];  /* Display text for CopyImage */
extern int far imagesize();
extern int far GetImage();
extern int far Message();

/* Save the selected rectangle on the clipboard. Calls Message and GetImage. */
int far CopyImage(int x, int y, long corner)
{
    int value;  /* Result from imagesize */

    if (!(value = imagesize(x, y, corner))) {
        return 0;
    }
    if (value == (-1) || ((unsigned)value) >= 65532u) {
        if (!CopyImageFlag) {
            Message(332, ClipbrdTxtImageTooLarge);
        }
        return 0;
    }
    ClipReady = value;
    GetImage(x, y, corner, ClipImage);
    ClipWidth = x;
    ClipHeight = y;
    ClipWidth += GraphLeft;
    ClipHeight += GraphTop;
    return 1;
}
