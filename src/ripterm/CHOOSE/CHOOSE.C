/* Display a list and return the selection or a cancellation. */

#include <dos.h>

typedef struct {
    int left, top, width, height;  /* Left, Top, Horizontal extent, Vertical extent */
} Window;

typedef struct {
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
} Rect;

extern unsigned ChooseValue, ChooseValue2;  /* Used together in Choose */
extern int ChooseValue3;  /* Shared by Choose and SaveChoice */
extern void far *(far *AllocHook)();
extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far bioskey();
extern int far farfree();
extern int far line();
extern int far outtextxy();
extern int far rectangle();
extern int far setcolor();
extern int far settextjustify();
extern int far settextstyle();
extern int far strlen();
extern int far toupper();
extern int far ShadeBox();
extern int far RaisedBox();
extern int far KeyClick();
extern int far CallHelp();
extern int far DrawLabel();
extern int far RaiseEdge();
extern int far MoveMouse();
extern int far LimitMouse();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far LeftButton();
extern int far MaxLabel();
extern int far CloseWindow();
extern long far OpenWindow();

/* Local call target for BCC. The object joiner resolves ChoiceAt in its own module. */
int far ChoiceAt() { }
/* Local call target for BCC. The object joiner resolves SaveChoice in its own module. */
int far SaveChoice() { }
/* Local call target for BCC. The object joiner resolves ChoiceKeys in its own module. */
int far ChoiceKeys() { }
/* Local call target for BCC. The object joiner resolves FindChoice in its own module. */
int far FindChoice(int count, char far *keys, char key) { }

/* Display a list and return the selection or a cancellation. */
int far Choose(int left, int top, int count, char far * far *labels,
               char far *title, int initial, int help)
{
    int choice;  /* Passed to SaveChoice */
    int key;  /* Result from bioskey */
    int scan;  /* Scan code */
    int width;  /* Result from MaxLabel */
    int height;  /* Vertical extent */
    int outerW;  /* Outer w */
    int outerH;  /* Outer h */
    int x;
    int y;
    int mx;  /* Passed to GetMouse */
    int my;  /* My */
    int saveX;  /* Passed to MoveMouse */
    int saveY;  /* Save y */
    int hot;  /* Result from ChoiceAt */
    int keyed;  /* Result from ChoiceKeys */
    int titleWidth;  /* Result from strlen */
    Window far *window;  /* Result from OpenWindow */
    Rect far *rect;  /* Result from AllocHook */
    char far *keys;  /* Result from AllocHook */

    choice = -1;
    keys = 0;
    settextstyle(0, 0, 0);
    settextjustify(0, 2);
    titleWidth = strlen(title);
    width = MaxLabel(count, labels);
    width = (((titleWidth > width ? titleWidth : width) + 4) * EditWidth) + 6;
    titleWidth = titleWidth * EditWidth;
    height = ((EditHeight + 5) * count) + 23;
    outerW = width + 12;
    outerH = height + 10;
    if (outerW <= MaxX && outerH <= MaxY && (rect =
        AllocHook(count * sizeof(Rect)))) {
        if (!(keys = AllocHook(count))) {
release:
            farfree(rect);
        } else {
            keyed = ChoiceKeys(count, labels, keys);
            GetMouse(&x, &y);
            saveX = x;
            saveY = y;
            if (left >= 0) {
                x = left;
            } else {
                if (left == -2) {
                    x = (MaxX - outerW) / 2;
                }
            }
            if (top >= 0) {
                y = top;
            } else {
                if (top == -2) {
                    y = (MaxY - outerH) / 2;
                }
            }
            if (x < 6) {
                x = 6;
            }
            if (y < 4) {
                y = 4;
            }
            if (((x + width) + 7) > (MaxX - 4)) {
                x = (MaxX - width) - 9;
            }
            if (((y + height) + 6) > (MaxY - 3)) {
                y = ((MaxY - 1) - height) - 7;
            }
            HideMouse();
            if (!(window = (Window far *)OpenWindow(x - 6, y - 4, outerW + 4,
                outerH + 2, 7, 7, 4))) {
                farfree(keys);
                goto release;
            }
            HideMouse();
            RaiseEdge(x, y, (x + width) + 3, (y + height) + 3, 4, 3);
            setcolor(0);
            rectangle(window->left, window->top, (window->left +
                window->width) - 1, (window->top + window->height) - 1);
            line(window->left + 1, window->top, window->left + 1,
                (window->top + window->height) - 1);
            line((window->left + window->width) - 2, window->top,
                (window->left + window->width) - 2, (window->top +
                    window->height) - 1);
            outtextxy((x + ((outerW - titleWidth) / 2)) + 1, y + 9, title);
            setcolor(14);
            outtextxy(x + ((outerW - titleWidth) / 2), y + 8, title);
            setcolor(0);
            rectangle(x + 6, y + 22, (x + width) - 3, y + height);
            RaisedBox(x + 5, y + 21, (x + width) - 2, (y + height) + 1);
            left = 0;
            while (left < count) {
                rect[left].left = x + 7;
                rect[left].top = (y + ((EditHeight + 5) * left)) + 23;
                rect[left].right = (x + width) - 4;
                rect[left].bottom = (rect[left].top + EditHeight) + 4;
                setcolor(0);
                DrawLabel(rect[left].left + (EditWidth << 1), rect[left].top +
                    3, labels[left]);
                ShadeBox(rect[left].left, rect[left].top, rect[left].right,
                    rect[left].bottom, 8, 15, 7);
                left++;
            }
            ShowMouse();
            LimitMouse(x + 7, y + 23, (x + width) - 4, (y + height) - 1);
            if (initial != -1 && initial < count) {
                MoveMouse(rect[initial].left + 1, rect[initial].top + 5);
            } else {
                MoveMouse(x + 6, y + 26);
            }
            if (!MouseInstalled) {
                HideMouse();
                SaveChoice(choice = initial, rect);
show:
                ShowMouse();
            }
poll:
            do {
                if (LeftButton()) {
                    do {
                    } while (LeftButton());
                    goto done;
                }
                if (bioskey(1)) {
                    scan = ((unsigned)((key = bioskey(0)) & 0xff00)) >> 8;
                    key = key & 255;
                    key = toupper(key);
                    if (scan == 59) {
                        CallHelp(help);
                        goto poll;
                    }
                    if (keyed && (left = FindChoice(count, keys,
                        ((char)key))) != -1) {
                        HideMouse();
                        SaveChoice(choice, rect);
                        choice = left;
                        goto done;
                    }
                    if (key == 27) {
                        HideMouse();
                        SaveChoice(choice, rect);
                        choice = -1;
                        goto done;
                    }
                    if (scan == 72) {
                        HideMouse();
                        SaveChoice(choice, rect);
                        if (--choice < 0) {
                            choice = count - 1;
                        }
                        SaveChoice(choice, rect);
                        goto update;
                    } else if (scan == 80) {
                        HideMouse();
                        SaveChoice(choice, rect);
                        if (++choice == count) {
                            choice = 0;
                        }
                        SaveChoice(choice, rect);
                        goto update;
                    } else if (scan == 71) {
                        HideMouse();
                        SaveChoice(choice, rect);
                        choice = 0;
                        SaveChoice(choice, rect);
                        goto update;
                    } else if (scan == 79) {
                        HideMouse();
                        SaveChoice(choice, rect);
                        choice = count - 1;
                    } else {
                        goto enter;
                    }
                    SaveChoice(choice, rect);
update:
                    GetMouse(&mx, &my);
                    MoveMouse(mx, rect[choice].top + 6);
                    goto show;
enter:
                    if (scan == 28) {
                        HideMouse();
                        SaveChoice(choice, rect);
                        goto done;
                    }
                    KeyClick();
                    goto poll;
                }
            } while (!MouseInstalled || (hot = ChoiceAt(count, rect)) ==
                choice);
            HideMouse();
            SaveChoice(choice, rect);
            choice = hot;
            SaveChoice(choice, rect);
            goto show;
done:
            HideMouse();
            if (choice >= 0) {
                SaveChoice(choice, rect);
                delay(40);
            }
            farfree(keys);
            farfree(rect);
            CloseWindow(window);
            ShowMouse();
            if (MK_FP(ChooseValue2, ChooseValue)) {
                farfree(MK_FP(ChooseValue2, ChooseValue));
                ChooseValue2 = 0;
                ChooseValue = 0;
                ChooseValue3 = 0;
            }
            LimitMouse(0, 0, MaxX, MaxY);
            MoveMouse(saveX, saveY);
        }
    }
    return choice;
}
