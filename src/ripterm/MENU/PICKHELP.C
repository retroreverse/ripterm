/* Let the user point to a command for help. */

typedef struct {
    char label[10];  /* Label */
    int help;  /* Help */
} Item;

typedef struct {
    Item *items;  /* Items */
    char rest[30];  /* Rest */
} Menu;

typedef struct {
    int left, top, width, height;  /* Left, Top, Horizontal extent, Vertical extent */
} Window;

extern Menu MenuItems[];  /* Menu items shared across routines */
extern int ScanCode;  /* Shared by PickHelp and PollKey */
extern char HelpMode;  /* Shared by KeyMenuBar and PickHelp */
extern char MenuTxtReceiveHelpOnTapEs[], MenuTxtSelectMenuOptionTh[];  /* Used together in PickHelp */
extern char MenuTxtNoHelpAvailable[];  /* Display text for PickHelp */
extern void FreeMouse(void), FullMouse(void), ShowMouse(void), HideMouse(void);
extern void GetMouse(int *, int *), ShowHelp(int), WarningBell(void);
extern int PollKey(void), LeftButton(void), RightButton(void);
extern Window *Notice(int, int, int, int, int, int, char *, char *);
extern void CloseWindow(Window *), Message(int, char *);

/* Local call target for BCC. The object joiner resolves KeyMenuBar in its own module. */
void KeyMenuBar(void) { }
/* Local call target for BCC. The object joiner resolves MouseMenu in its own module. */
int MouseMenu(int *menu, int *row) { }

/* Let the user point to a command for help. Uses FreeMouse and FullMouse. */
void PickHelp(void)
{
    Window *win;  /* Result from Notice */
    int x, y, menu, row;  /* Passed to MouseMenu, Row number */

    FreeMouse();
    if (!(win = Notice(7, 7, 1, 1, 93, 139, MenuTxtSelectMenuOptionTh,
                       MenuTxtReceiveHelpOnTapEs))) {
        WarningBell();
        return;
    }
    ShowMouse();
    for (;;) {
        if (PollKey())
            break;
        if (ScanCode == 59)
            ShowHelp(102);
        else if (ScanCode == 68) {
            HelpMode = 1;
            KeyMenuBar();
            HelpMode = 0;
        } else if (LeftButton()) {
            GetMouse(&x, &y);
            while (LeftButton())
                ;
            if (win->left <= x && win->left + win->width - 1 >= x &&
                win->top <= y && win->top + win->height - 1 >= y)
                break;
        } else if (RightButton() && MouseMenu(&menu, &row)) {
            if (MenuItems[menu].items[row].help != -1)
                ShowHelp(MenuItems[menu].items[row].help);
            else
                Message(385, MenuTxtNoHelpAvailable);
        }
    }
    HideMouse();
    CloseWindow(win);
    FullMouse();
    ShowMouse();
}
