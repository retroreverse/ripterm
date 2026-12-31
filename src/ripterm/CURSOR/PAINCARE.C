/* Paint caret. */

extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int MouseVisible;  /* Mouse visible shared across routines */
extern char SavedCell[];  /* Shared by HideCaret and PaintCaret */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far putimage();
extern int far setviewport();
extern int far CellHeight();
extern int far CellWidth();
extern int far GetImage();
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves CaretRect in its own module. */
int far CaretRect() { }

/* Paint caret. Uses HideMouse and ShowMouse. */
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
