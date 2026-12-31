/* Edit caret. */

extern int EditImage;  /* Edit image shared across routines */
extern long WorkBuf;  /* Working buffer used by AboutPanel */
extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far putimage();
extern int far GetImage();

/* Edit caret. Calls GetImage. */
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
