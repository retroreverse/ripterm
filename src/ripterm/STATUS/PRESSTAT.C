/* Press status. */

extern long WorkBuf;
extern int far putimage();
extern int far GetImage();
extern int far ShowMouse();
extern int far HideMouse();
extern int far LeftButton();

void far PressStatus(int x, int y, long image)
{
    HideMouse();
    GetImage(x, y, image, WorkBuf);
    putimage(x, y, WorkBuf, 4);
    ShowMouse();
    do {
    } while (LeftButton());
    HideMouse();
    putimage(x, y, WorkBuf, 0);
    ShowMouse();
}
