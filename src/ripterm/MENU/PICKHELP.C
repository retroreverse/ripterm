/* Let the user point to a command for help. */

typedef struct {
    char label[10];
    int help;
} Item;

typedef struct {
    Item *items;
    char rest[30];
} Menu;

typedef struct {
    int left, top, width, height;
} Window;

extern Menu MenuItems[];
extern int ScanCode;
extern char HelpMode;
extern char MenuTxtReceiveHelpOnTapEs[], MenuTxtSelectMenuOptionTh[];
extern char MenuTxtNoHelpAvailable[];
extern void FreeMouse(void), FullMouse(void), ShowMouse(void), HideMouse(void);
extern void GetMouse(int *, int *), ShowHelp(int), WarningBell(void);
extern int PollKey(void), LeftButton(void), RightButton(void);
extern Window *Notice(int, int, int, int, int, int, char *, char *);
extern void CloseWindow(Window *), Message(int, char *);

void KeyMenuBar(void) { }
int MouseMenu(int *menu, int *row) { }

void PickHelp(void)
{
    Window *win;
    int x, y, menu, row;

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
