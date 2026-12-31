/* Hide caret. */

extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextBottom;
extern int CaretState;
extern int CaretImage;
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
extern int far ShowMouse();
extern int far HideMouse();

int far CaretRect() { }

void far HideCaret(void)
{
    int temp;
    int temp2;
    int temp3;

    if ((TextLeft != 0 || TextTop != 0 || TextRight != 0 || TextBottom != 0)
        && CaretImage) {
        if ((temp3 = MouseVisible)) {
            HideMouse();
        }
        CaretRect((char far *)&temp, (char far *)&temp2);
        if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
            setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
                (ViewBottom = MaxY), 1);
        }
        putimage(temp, temp2, SavedCell, 0);
        if (temp3) {
            ShowMouse();
        }
    }
    CaretState = 1;
    CaretImage = 0;
}
