/* Show a button press and update the rest of its group. */

typedef struct {
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
    unsigned flags;  /* Option bits */
    int invert, style;  /* Invert, Style */
    char icon, type;  /* Icon, Type code */
    int group;  /* Group */
    char down, label[38];  /* Down, Label */
    unsigned options;  /* Options */
    char extra[13];  /* Extra */
} MouseButton;

extern MouseButton *Buttons;  /* Buttons shared across routines */
extern int ViewLeft, ViewTop, ViewRight, ViewBottom, MaxX, MaxY;  /* Used together in AutoZmodem */
extern unsigned WorkBuf, WorkSeg;  /* Used together in ClearLink */
extern void far GetImage(), far putimage(), far setviewport();
extern void far ShowMouse(void), far HideMouse(void);
extern int far LeftButton(void);

#define IMAGE WorkBuf, WorkSeg
#define X Buttons[button].left
#define Y Buttons[button].top
#define RECT X, Y, Buttons[button].right, Buttons[button].bottom

extern unsigned char ButtonCount;  /* Button count shared across routines */
extern void far FocusOn(void), far InvertGroup(int);
extern void far PaintIconButton(int, int);

#define GROUP 0x4000
#define WAIT_UP() { ShowMouse(); while (LeftButton()) ; HideMouse(); }

/* Show a button press and update the rest of its group. Uses HideMouse and
   PaintIconButton. */
void far FlashButton(int button, int wait)
{
    int i;

    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX)
        setviewport(ViewLeft = 0, ViewTop = 0,
                    ViewRight = MaxX, ViewBottom = MaxY, 1);
    if (!Buttons[button].invert) {
        if (Buttons[button].icon == 0) {
            if (wait)
                WAIT_UP()
            return;
        }
        if (!(Buttons[button].flags & 0x1000) &&
            !(Buttons[button].flags & GROUP) &&
            !(Buttons[button].options & 1)) {
            if (wait)
                WAIT_UP()
            return;
        }
    }
    HideMouse();
    FocusOn();
    InvertGroup(-1);
    if (Buttons[button].icon == 0) {
        GetImage(RECT, IMAGE);
        putimage(X, Y, IMAGE, 4);
        if (wait)
            WAIT_UP()
        putimage(X, Y, IMAGE, 0);
        if (wait) {
            ShowMouse();
            while (LeftButton())
                ;
        }
    } else if (Buttons[button].flags & GROUP) {
        for (i = 0; i < ButtonCount; i++) {
            if (i != button && (Buttons[i].flags & GROUP) &&
                Buttons[i].group == Buttons[button].group &&
                Buttons[i].down) {
                PaintIconButton(i, 0);
                Buttons[i].down = 0;
            }
        }
        if (Buttons[button].down == 0)
            PaintIconButton(button, 1);
        if (wait)
            WAIT_UP()
        Buttons[button].down = 1;
    } else if (Buttons[button].options & 1) {
        Buttons[button].down = !Buttons[button].down;
        HideMouse();
        PaintIconButton(button, Buttons[button].down);
        if (wait)
            WAIT_UP()
        ShowMouse();
    } else if (Buttons[button].down) {
        PaintIconButton(button, 0);
        if (wait)
            WAIT_UP()
        PaintIconButton(button, 1);
        ShowMouse();
    } else {
        PaintIconButton(button, 1);
        if (wait)
            WAIT_UP()
        PaintIconButton(button, 0);
    }
    ShowMouse();
}
