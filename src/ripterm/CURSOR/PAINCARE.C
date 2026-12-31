/* Paint caret. */

extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int MouseVisible;
extern char SavedCell[];
extern int MaxY;
extern int MaxX;
extern int far putimage();
extern int far setviewport();
extern int far CellHeight();
extern int far CellWidth();
extern int far GetImage();
extern int far ShowMouse();
extern int far HideMouse();

int far CaretRect() { }

void far PaintCaret(void)
{
    int temp;
    int temp2;
    int temp3;

    if ((temp = MouseVisible)) {
        HideMouse();
    }
    CaretRect((char far *)&temp2, (char far *)&temp3);
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    GetImage(temp2, temp3, (temp2 + (CellWidth())) - 1, (temp3 +
        (CellHeight())) - 1, SavedCell);
    putimage(temp2, temp3, SavedCell, 4);
    if (temp) {
        ShowMouse();
    }
}
