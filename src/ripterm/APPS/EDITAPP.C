/* Edit the command and options for one application. */

typedef struct {
    int left, top, width, height;  /* Left, Top, Horizontal extent, Vertical extent */
} Window;

extern char AppOkRect[];  /* Referenced by EditApp */
extern char EditAppCtrl[];  /* Referenced by EditApp */
extern char AppCtrl8;  /* App ctrl 8 shared across routines */
extern char AppCtrl9;  /* App ctrl 9 shared across routines */
extern char AppCtrl10;  /* App ctrl 10 shared across routines */
extern char AppFmtApplicationDEditor[];  /* Format template for EditApp */
extern char AppTxtApplicationsDialog[];  /* Display text for EditApp */
extern unsigned PaneSize, PaneSizeHi;  /* Used together in EditApp */
extern int far bioskey();
extern int far line();
extern int far outtextxy();
extern int far setcolor();
extern int far settextjustify();
extern int far settextstyle();
extern int far sprintf();
extern int far textwidth();
extern int far RaisedBox();
extern int far KeyClick();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far CloseWindow();
extern long far OpenWindow();
extern int far DoDialog();
extern int far ButtonRect();
extern int far ShowButton();
extern int far ShowButtons();
extern int far LowMemory();
extern int far ShowHelp();

/* Local call target for BCC. The object joiner resolves InitAppButtons in its own module. */
int far InitAppButtons() { }
/* Local call target for BCC. The object joiner resolves ReadAppButtons in its own module. */
int far ReadAppButtons() { }

/* Edit the command and options for one application. Uses InitAppButtons and CloseWindow. */
int far EditApp(int number)
{
    int key, scan, button;  /* Result from textwidth, Dispatch selector, Result from DoDialog */
    Window far *window;  /* Result from OpenWindow */
    int x;
    int y;
    int shift;  /* Result from bioskey */
    char title[80];  /* Passed to sprintf */

    sprintf(title, AppFmtApplicationDEditor, number);
    InitAppButtons();
    if (!(window = (Window far *)OpenWindow(0, 75, 640, 162, 7, 7, 13))) {
        LowMemory(PaneSize, PaneSizeHi, AppTxtApplicationsDialog);
        return 0;
    }
    HideMouse();
    RaisedBox(window->left + 9, window->top + 7, (window->left +
        window->width) - 10, (window->top + window->height) - 8);
    setcolor(8);
    line(10, 98, 629, 98);
    setcolor(15);
    line(10, 99, 629, 99);
    settextstyle(0, 0, 1);
    settextjustify(0, 2);
    key = textwidth(title);
    setcolor(0);
    outtextxy(window->left + ((640 - key) / 2), window->top + 12, title);
    setcolor(14);
    outtextxy((window->left + ((640 - key) / 2)) - 1, window->top + 11, title);
    ShowButtons(window, 13, AppOkRect);
    setcolor(0);
    for (;;) {
        ShowMouse();
retry:
        while (!((GetMouse(&x, &y)) & 1)) {
            key = bioskey(1);
            shift = bioskey(2);
            scan = key;
            scan >>= 8;
            scan &= 255;
            key &= 255;
            if (key == 27) {
                bioskey(0);
                button = 0;
                goto finish;
            }
            if ((!key && scan) || (scan && shift & 8)) {
                switch (scan) {
                case 35:
                case 59:
                    bioskey(0);
                    button = 2;
                    break;
                case 37:
                    bioskey(0);
                    button = 0;
                    break;
                case 38:
                    bioskey(0);
                    button = 1;
                    break;
                case 32:
                    bioskey(0);
                    button = 3;
                    break;
                case 46:
                    bioskey(0);
                    button = 5;
                    break;
                case 18:
                    bioskey(0);
                    button = 7;
                    break;
                case 49:
                    bioskey(0);
                    button = 9;
                    break;
                case 30:
                    bioskey(0);
                    button = 10;
                    break;
                case 17:
                    bioskey(0);
                    button = 11;
                    break;
                case 25:
                    bioskey(0);
                    button = 12;
                    break;
                default:
                    if (key) {
                        goto dialog;
                    }
                    bioskey(0);
                    KeyClick();
                    continue;
                }
                ButtonRect(button, window->left, window->top, (window->left +
                    window->width) - 1, (window->top + window->height) - 1,
                        &x, &y, AppOkRect);
                break;
            }
            if (key)
                goto dialog;
        }
dialog:
        button = DoDialog(window, x, y, 13, AppOkRect);
        if (button < 0) {
            goto retry;
        }
        switch (button) {
        case 0:
            ReadAppButtons();
            button = 1;
            break;
        case 1:
            button = 0;
            break;
        case 2:
            ShowHelp(559);
            goto retry;
        case 9:
        case 10:
        case 11:
            AppCtrl8 = 0;
            AppCtrl9 = 0;
            AppCtrl10 = 0;
            EditAppCtrl[button * 56] = 1;
            HideMouse();
            ShowButton(window, 9, AppOkRect);
            ShowButton(window, 10, AppOkRect);
            ShowButton(window, 11, AppOkRect);
            continue;
        default:
            goto retry;
        }
        break;
    }
finish:
    CloseWindow(window);
    return button;
}
