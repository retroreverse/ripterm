/* Save the selected rectangle on the clipboard. */

extern long ClipImage;
extern char CopyImageFlag;
extern int GraphLeft;
extern int GraphTop;
extern int ClipReady;
extern int ClipWidth;
extern int ClipHeight;
extern char ClipbrdTxtImageTooLarge[];
extern int far imagesize();
extern int far GetImage();
extern int far Message();

int far CopyImage(int x, int y, long corner)
{
    int value;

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
