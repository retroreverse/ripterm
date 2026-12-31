/* Hide caret. */

extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextBottom;  /* Text bottom shared across routines */
extern int CaretState;  /* Caret state shared across routines */
extern int CaretImage;  /* Caret image shared across routines */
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
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves CaretRect in its own module. */
int far CaretRect() { }

/* Hide caret. Uses HideMouse and ShowMouse. */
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
