/* Select and edit the keyboard macros. */

typedef struct {
    int left, top;
} Window;

extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern char MacroTable[];
extern char MacroMarks[];
extern char MacroTxtMacroDialog[];
extern int KeyScan;
extern int MaxY;
extern int MaxX;
extern int far bioskey();
extern int far line();
extern int far setcolor();
extern int far setviewport();
extern int far KeyClick();
extern int far RaiseEdge();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far SunkenRim();
extern int far CloseWindow();
extern long far OpenWindow();
extern int far DialogKey();
extern int far DoDialog();
extern int far ShowButton();
extern int far ShowButtons();
extern int far LowMemory();
extern int far ShowHelp();

int far InitMacros() { }
int far UnmarkMacros() { }
int far MacroHome() { }
int far MacroEnd() { }
int far MacroPageUp() { }
int far MacroPageDown() { }
int far MacroUp() { }
int far MacroDown() { }
int far MacroText() { }
int far ClearMacros() { }
int far DeleteMacros() { }
int far EditMarked() { }
int far SaveMacros() { }
int far LoadMacros() { }
int far FreeMacroRows() { }
int far AllocMacroRows() { }

void far MacroDialog(void)
{
    int key, button, row;
    Window far *window;
    int x;
    int y;

    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    if (!(AllocMacroRows())) {
        LowMemory(0L, MacroTxtMacroDialog);
    }
    UnmarkMacros();
    if (!(window = (Window far *)OpenWindow(20, 30, 586, 230, 7, 7, 45))) {
        FreeMacroRows();
        LowMemory(0L, MacroTxtMacroDialog);
    } else {
        HideMouse();
        InitMacros();
        ShowButtons(window, 15, MacroTable);
        SunkenRim(window->left + 415, window->top + 55, window->left + 435,
            window->top + 135);
        setcolor(0);
        line(window->left + 416, window->top + 71, window->left + 434,
            window->top + 71);
        line(window->left + 416, window->top + 120, window->left + 434,
            window->top + 120);
        RaiseEdge(window->left + 418, window->top + 74, window->left + 432,
            window->top + 117, 2, 2);
        for (;;) {
            ShowMouse();
poll:
            while (!((GetMouse(&x, &y)) & 1)) {
                KeyScan = ((unsigned)((key = bioskey(1)) & (-256))) >> 8;
                key &= 255;
                if (key == 27) {
                    bioskey(0);
                    goto close;
                }
                if (KeyScan) {
                    switch (KeyScan) {
                    case 59:
                        bioskey(0);
                        ShowHelp(365);
                        goto checkKey;
                    case 71:
                        bioskey(0);
                        MacroPageUp(window);
                        break;
                    case 79:
                        bioskey(0);
                        MacroPageDown(window);
                        break;
                    case 73:
                        bioskey(0);
                        MacroHome(window);
                        break;
                    case 81:
                        bioskey(0);
                        MacroEnd(window);
                        break;
                    case 72:
                        bioskey(0);
                        MacroUp(window);
                        break;
                    case 80:
                        bioskey(0);
                        MacroDown(window);
                        break;
                    case 18:
                        bioskey(0);
                        EditMarked(window);
                        break;
                    case 32:
                        bioskey(0);
                        DeleteMacros(window);
                        break;
                    case 19:
                        bioskey(0);
                        ClearMacros(window);
                        break;
                    case 31:
                        bioskey(0);
                        SaveMacros();
                        goto checkKey;
                    case 38:
                        bioskey(0);
                        LoadMacros(window);
                        break;
                    case 24:
                    case 28:
                    case 46:
                        bioskey(0);
                        goto close;
                    default:
                        goto badKey;
                    }
                    goto checkKey;
badKey:
                    bioskey(0);
                    KeyClick();
                    continue;
                }
checkKey:
                if (DialogKey(15, MacroTable)) {
                    break;
                }
            }
            button = DoDialog(window, x, y, 15, MacroTable);
            if (button < 0) {
                goto poll;
            }
            switch (button) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                HideMouse();
                if (MacroText(button)) {
                    MacroMarks[button * 56] = 0;
                    ShowButton(window, button, MacroTable);
                    continue;
                }
                for (row = 1; row <= 5; row++) {
                    if (button != row && !(bioskey(2) & 3)
                        && MacroMarks[row * 56] != 0) {
                        MacroMarks[row * 56] = 0;
                        ShowButton(window, row, MacroTable);
                    }
                }
                continue;
            case 6:
                EditMarked(window);
                break;
            case 7:
                DeleteMacros(window);
                break;
            case 8:
                ClearMacros(window);
                break;
            case 9:
                SaveMacros();
                goto poll;
            case 10:
                LoadMacros(window);
                break;
            case 11:
                MacroUp(window);
                break;
            case 12:
                MacroDown(window);
                break;
            case 13:
            case 14:
                goto close;
            default:
                goto poll;
            }
            goto poll;
        }
close:
        CloseWindow(window);
        FreeMacroRows();
    }
}
