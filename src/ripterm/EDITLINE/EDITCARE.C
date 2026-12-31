/* Edit caret. */

extern int EditImage;
extern long WorkBuf;
extern int EditWidth;
extern int EditHeight;
extern int far putimage();
extern int far GetImage();

void far EditCaret(int x, int y)
{
    if (EditImage) {
        GetImage(x, (y - EditHeight) + 1, (x + EditWidth) - 1, y + 1, WorkBuf);
        putimage(x, (y - EditHeight) + 1, WorkBuf, 4);
        return;
    }
    GetImage(x, y + 1, (x + EditWidth) - 1, y + 3, WorkBuf);
    putimage(x, y + 1, WorkBuf, 4);
}
