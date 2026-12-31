/* Highlight a mouse region until the left button comes up. */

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

extern unsigned far imagesize(int, int, int, int);

/* Highlight a mouse region until the left button comes up. Called by ClickButton. */
void far TrackButton(int button)
{
    int size;  /* Result from imagesize */

    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX)
        setviewport(ViewLeft = 0, ViewTop = 0,
                    ViewRight = MaxX, ViewBottom = MaxY, 1);
    if (Buttons[button].invert) {
        size = imagesize(RECT);
        if (size != -1 && size < 32767) {
            HideMouse();
            GetImage(RECT, IMAGE);
            putimage(X, Y, IMAGE, 4);
            ShowMouse();
            while (LeftButton())
                ;
            HideMouse();
            putimage(X, Y, IMAGE, 0);
            ShowMouse();
        } else {
            ShowMouse();
            while (LeftButton())
                ;
            HideMouse();
        }
    } else {
        while (LeftButton())
            ;
    }
}
