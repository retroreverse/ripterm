/* Terminal mouse actions. */

extern char TextLeft;  /* Text left shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char TextRows;  /* Text rows shared across routines */
extern long GraphClick;  /* Graph click shared across routines */
extern long TextClick;  /* Text click shared across routines */
extern char InTextWindow;  /* Shared by MouseAction and ExpandVar */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int MouseEnabled;  /* Mouse enabled shared across routines */
extern int ButtonMask;  /* Referenced by MouseAction */
extern char MenuChoice[];  /* Referenced by MouseAction */
extern char MenuNumber[];  /* Referenced by MouseAction */
extern int HitField;  /* Referenced by MouseAction */
extern char ClickY[];  /* Referenced by MouseAction */
extern char ClickX[];  /* Referenced by MouseAction */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far setviewport();
extern int far FullMouse();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far StatusClick();
extern int far HostCommand();
extern int far HitButton();
extern int far ClickButton();
extern int far FreeMouse();
extern int far GetMouse();
extern int far ShowMouse();
extern int far LeftButton();
extern int far MouseMenu();
extern int far MenuLocks();
extern int far MenuHelp();

/* Determine the mouse action. Uses FullMouse and HostCommand. */
int far MouseAction(void)
{
    (*(long *)MenuChoice) = 0L;
    FullMouse();
    ButtonMask = GetMouse(ClickX, ClickY);
    if (ButtonMask & 2) {  /* right button brings up the menu */
        if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
            setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
                (ViewBottom = MaxY), 1);
        }
        MenuLocks();
        FreeMouse();
        MouseEnabled = 1;
        if (MouseMenu(MenuNumber, MenuChoice)) {
            FullMouse();
            MenuHelp((*(int *)MenuNumber), (*(int *)MenuChoice), 0);
        }
        FullMouse();
    } else {
        if (ButtonMask & 1) {
            if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight !=
                MaxX) {
                setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
                    (ViewBottom = MaxY), 1);
            }
            ShowMouse();
            if (!(StatusClick((*(int *)ClickX), (*(int *)ClickY)))) {
                if ((HitField = HitButton((*(int *)ClickX), (*(int
                    *)ClickY))) >= 0) {
                    return ClickButton(HitField, 1);
                }
                do {
                } while (LeftButton());
                if (TextClick && (ScreenX(0, TextLeft)) <= (*(int *)ClickX)
                    && (((ScreenX(TextCols - 1, TextLeft)) + (CellWidth())) -
                    1) >= (*(int *)ClickX) && (ScreenY(0, TextTop)) <= (*(int
                    *)ClickY) && (((ScreenY(TextRows - 1, TextTop)) +
                    (CellHeight())) - 1) >= (*(int *)ClickY)) {
                    InTextWindow = 1;
                    HostCommand(0L, TextClick);
                    InTextWindow = 0;
                } else {
                    if (GraphClick) {
                        HostCommand(0L, GraphClick);
                    }
                }
            }
        } else {
            MouseEnabled = 1;
        }
    }
    return 1;
}
