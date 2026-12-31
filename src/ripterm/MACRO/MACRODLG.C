/* Select and edit the keyboard macros. */

typedef struct {
    int left, top;  /* Left, Top */
} Window;

extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern char MacroTable[];  /* Shared by DrawMacros and MacroDialog */
extern char MacroMarks[];  /* Macro marks shared across routines */
extern char MacroTxtMacroDialog[];  /* Display text for MacroDialog */
extern int KeyScan;  /* Key scan shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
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

/* Local call target for BCC. The object joiner resolves InitMacros in its own module. */
int far InitMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }
/* Local call target for BCC. The object joiner resolves MacroHome in its own module. */
int far MacroHome() { }
/* Local call target for BCC. The object joiner resolves MacroEnd in its own module. */
int far MacroEnd() { }
/* Local call target for BCC. The object joiner resolves MacroPageUp in its own module. */
int far MacroPageUp() { }
/* Local call target for BCC. The object joiner resolves MacroPageDown in its own module. */
int far MacroPageDown() { }
/* Local call target for BCC. The object joiner resolves MacroUp in its own module. */
int far MacroUp() { }
/* Local call target for BCC. The object joiner resolves MacroDown in its own module. */
int far MacroDown() { }
/* Local call target for BCC. The object joiner resolves MacroText in its own module. */
int far MacroText() { }
/* Local call target for BCC. The object joiner resolves ClearMacros in its own module. */
int far ClearMacros() { }
/* Local call target for BCC. The object joiner resolves DeleteMacros in its own module. */
int far DeleteMacros() { }
/* Local call target for BCC. The object joiner resolves EditMarked in its own module. */
int far EditMarked() { }
/* Local call target for BCC. The object joiner resolves SaveMacros in its own module. */
int far SaveMacros() { }
/* Local call target for BCC. The object joiner resolves LoadMacros in its own module. */
int far LoadMacros() { }
/* Local call target for BCC. The object joiner resolves FreeMacroRows in its own module. */
int far FreeMacroRows() { }
/* Local call target for BCC. The object joiner resolves AllocMacroRows in its own module. */
int far AllocMacroRows() { }

/* Select and edit the keyboard macros. Uses AllocMacroRows and CloseWindow. */
void far MacroDialog(void)
{
    int key, button, row;  /* Result from bioskey, Result from DoDialog */
    Window far *window;  /* Result from OpenWindow */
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
