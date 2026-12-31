/* Highlight a mouse region until the left button comes up. */

typedef struct {
    int left, top, right, bottom;
    unsigned flags;
    int invert, style;
    char icon, type;
    int group;
    char down, label[38];
    unsigned options;
    char extra[13];
} MouseButton;

extern MouseButton *Buttons;
extern int ViewLeft, ViewTop, ViewRight, ViewBottom, MaxX, MaxY;
extern unsigned WorkBuf, WorkSeg;
extern void far GetImage(), far putimage(), far setviewport();
extern void far ShowMouse(void), far HideMouse(void);
extern int far LeftButton(void);

#define IMAGE WorkBuf, WorkSeg
#define X Buttons[button].left
#define Y Buttons[button].top
#define RECT X, Y, Buttons[button].right, Buttons[button].bottom

extern unsigned far imagesize(int, int, int, int);

void far TrackButton(int button)
{
    int size;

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
