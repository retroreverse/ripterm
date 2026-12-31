/* Handle keyboard selection from the menu bar. */

typedef struct {
    int value;  /* Working value */
    char rest[32];  /* Rest */
} MenuField;

typedef struct {
    char *title;  /* Title */
    char rest[30];  /* Rest */
} MenuName;

extern MenuField MenuLeft[], MenuRight[];  /* Used together in CountLines */
extern MenuName MenuTitles[];  /* Menu titles shared across routines */
extern unsigned MessageBuf, MessageSeg, HostBuffer, HostBufSeg;  /* Group of 4 shared values */
extern int MenuHeight, KeyMenuBarValue, TransferValue, MouseEnabled;  /* Group of 4 shared values */
extern int ViewLeft, ViewRight, ViewTop, ViewBottom, MaxX, MaxY;  /* Used together in AutoZmodem */
extern char HelpMode;  /* Shared by KeyMenuBar and PickHelp */

extern int bioskey(int), toupper(int), getx(void), gety(void);
extern int textwidth(char *);
extern void HideMouse(void), ShowMouse(void), SystemFace(void);
extern void setviewport(int, int, int, int, int), setcolor(int);
extern void settextjustify(int, int), moveto(int, int), outtext(char *);
extern void GetImage(int, int, int, int, unsigned, unsigned);
extern void putimage(int, int, unsigned, unsigned, int);
extern void ShadeBox(int, int, int, int, int, int, int);
extern void KeyClick(void), MenuHelp(int, int, int);

/* Local call target for BCC. The object joiner resolves MenuBar in its own module. */
void MenuBar(void) { }
/* Local call target for BCC. The object joiner resolves HiliteItem in its own module. */
int HiliteItem(int menu, int item, int raised) { }
/* Local call target for BCC. The object joiner resolves PullDown in its own module. */
int PullDown(int menu, int x) { }
/* Local call target for BCC. The object joiner resolves DropMenu in its own module. */
int DropMenu(int menu, int hilite) { }
/* Local call target for BCC. The object joiner resolves FirstItem in its own module. */
int FirstItem(int menu) { }
/* Local call target for BCC. The object joiner resolves LastItem in its own module. */
int LastItem(int menu) { }
/* Local call target for BCC. The object joiner resolves NextItem in its own module. */
int NextItem(int menu, int item) { }
/* Local call target for BCC. The object joiner resolves PrevItem in its own module. */
int PrevItem(int menu, int item) { }

#define Current KeyMenuBarValue
#define InvertTitle() \
    GetImage(MenuLeft[Current].value, 0, MenuRight[Current].value, \
             MenuHeight + 7, HostBuffer, HostBufSeg); \
    putimage(MenuLeft[Current].value, 0, HostBuffer, HostBufSeg, 4)

/* Handle keyboard selection from the menu bar. Uses HideMouse and MenuHelp. */
void KeyMenuBar(void)
{
    int item = -1, menu = 0, selected, open = 0, repeat = 0;  /* Result from FirstItem */
    int i, scan, left, bottom, right, key;  /* Scan code, Result from getx, Result from gety, Right, Result from bioskey */

    TransferValue = 0;
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX)
        setviewport(ViewLeft = 0, ViewTop = 0, ViewRight = MaxX,
                    ViewBottom = MaxY, 1);
    do {
        HideMouse();
        MouseEnabled = 0;
        selected = 0;
        GetImage(0, 0, MaxX, MenuHeight + 8, MessageBuf, MessageSeg);
        MenuBar();
        setcolor(0);
        SystemFace();
        settextjustify(0, 0);
        moveto(0, MenuHeight + 5);
        bottom = gety();
        for (i = 0; i < 7; i++) {
            left = getx();
            outtext(MenuTitles[i].title);
            right = left + textwidth(MenuTitles[i].title) - 1;
            ShadeBox(left, 0, right, bottom + 2, 8, 15, 7);
            setcolor(0);
        }
        ShadeBox(right + 1, 0, MaxX, bottom + 2, 8, 15, 7);
        if (Current != -1) {
            menu = Current;
            Current = -1;
        }
        for (;;) {
            if (menu != Current) {
                Current = menu;
                InvertTitle();
                if (open) {
                    PullDown(Current, 0);
                    if (!repeat) {
                        if ((item = FirstItem(Current)) >= 0)
                            HiliteItem(Current, item, 1);
                    } else if (item >= 0)
                        HiliteItem(Current, item, 1);
                }
            }
            repeat = 0;
            while (!bioskey(1))
                ;
            key = bioskey(0);
            scan = (key >> 8) & 255;
            key &= 255;
            key = toupper(key);
            if (key == 27) {
                if (!open)
                    break;
                DropMenu(Current, 0);
                open = 0;
            } else if (scan == 75) {
                if (open)
                    DropMenu(Current, 0);
                InvertTitle();
                if (--menu < 0)
                    menu = 6;
            } else if (scan == 77) {
                if (open)
                    DropMenu(Current, 0);
                InvertTitle();
                if (++menu == 7)
                    menu = 0;
            } else if (scan == 80) {
                if (!open) {
                    PullDown(Current, 0);
                    open = 1;
                    if ((item = FirstItem(Current)) >= 0)
                        HiliteItem(Current, item, 1);
                } else if (item >= 0) {
                    HiliteItem(Current, item, 0);
                    item = NextItem(Current, item);
                    HiliteItem(Current, item, 1);
                } else
                    KeyClick();
            } else if (scan == 72) {
                if (!open) {
                    item = 0;
                    KeyClick();
                } else if (item >= 0) {
                    HiliteItem(Current, item, 0);
                    item = PrevItem(Current, item);
                    HiliteItem(Current, item, 1);
                } else
                    KeyClick();
            } else if (scan == 71) {
                if (!open) {
                    if (Current != 0) {
                        InvertTitle();
                        menu = 0;
                    }
                } else if (item >= 0) {
                    HiliteItem(Current, item, 0);
                    item = FirstItem(Current);
                    HiliteItem(Current, item, 1);
                } else
                    KeyClick();
            } else if (scan == 79) {
                if (!open) {
                    if (Current != 6) {
                        InvertTitle();
                        menu = 6;
                    }
                } else if (item >= 0) {
                    HiliteItem(Current, item, 0);
                    item = LastItem(Current);
                    HiliteItem(Current, item, 1);
                } else
                    KeyClick();
            } else if (scan == 28) {
                if (!open) {
                    PullDown(Current, 0);
                    open = 1;
                    if ((item = FirstItem(Current)) >= 0)
                        HiliteItem(Current, item, 1);
                } else {
                    selected = 1;
                    break;
                }
            } else if (!open && scan == 81) {
                PullDown(Current, 0);
                open = 1;
                if ((item = FirstItem(Current)) >= 0)
                    HiliteItem(Current, item, 1);
            } else if (open && scan == 73) {
                DropMenu(Current, 0);
                open = 0;
            } else
                KeyClick();
        }
        if (open)
            DropMenu(Current, 0);
        putimage(0, 0, MessageBuf, MessageSeg, 0);
        MouseEnabled = 1;
        ShowMouse();
        if (!selected)
            return;
        MenuHelp(Current, item, HelpMode);
        repeat = 1;
    } while (!TransferValue);
}
