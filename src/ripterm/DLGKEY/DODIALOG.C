/* Process mouse clicks and key presses for a dialog's controls. */

#include <bios.h>
#include <string.h>

#pragma option -a-

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

typedef struct {
    int x, y, flags;  /* Horizontal and vertical position */
    void far *normal, *pressed;  /* Normal, Pressed */
    int face, size;  /* Face, Storage size */
    char far *label;  /* Label */
    int limit;  /* Upper bound */
    char far *text;  /* Text buffer */
    char down;  /* Down */
    unsigned char latch;  /* Latch */
    char color, active;  /* Display color, Active */
    void (far *action)();  /* Action callback */
    unsigned char scan;  /* Scan code */
    int enter, edit, help;  /* Enter, Edit, Help */
    char spare[5];  /* Spare */
    int height, width;  /* Vertical extent, Horizontal extent */
    int (far *check)();  /* Check callback */
} DlgButton;

#pragma option -a.

extern int MouseEnabled;  /* Mouse enabled shared across routines */
extern void far RaiseEdge();
extern void far LowerEdge();
extern void far RaisedRim();
extern void far ShowMouse();
extern void far HideMouse();
extern int far LeftButton();
extern void far SunkenRim();
extern void far ButtonRect();
extern void far ShowButton();
extern void far TitleRect();
extern int far NextButton();
extern int far PrevButton();
extern int far EditLine();

/* Local call target for BCC. The object joiner resolves ButtonKey in its own module. */
int far ButtonKey() {}
/* Local call target for BCC. The object joiner resolves DefaultButton in its own module. */
int far DefaultButton() {}

/* Process mouse clicks and key presses for a dialog's controls. */
int far DoDialog(Window far *win, int mx, int my, int count,
                 DlgButton far *buttons)
{
    int ret, byKey, byMouse, bx, by, rx, ry, scan;  /* Result from EditLine, By key, By mouse, Bx, By, Receive, Ry, Result from bioskey */
    int ex1, ey1, ex2, ey2;  /* Passed to LowerEdge, Ey 1, Ex 2, Ey 2 */
    char saved[128];
    int i;

    byKey = 0;
    byMouse = 0;
    if (ButtonKey(count, buttons) || DefaultButton(count, buttons)) {
        scan = bioskey(1) >> 8;
        if (scan == 59)
            return -1;
    } else {
        scan = 0;
    }
    for (i = 0; i < count; i++) {
        if (!buttons[i].active)
            continue;
        ButtonRect(i, win->x, win->y, win->x + win->width - 1,
                   win->y + win->height - 1, &bx, &by, buttons);
        rx = bx + buttons[i].width - 1;
        ry = by + buttons[i].height - 1;
        if (scan && (buttons[i].edit ||
                     (scan == 0x1c && buttons[i].enter) ||
                     buttons[i].scan == scan)) {
            byKey = 1;
        } else if (mx >= bx && mx <= rx && my >= by && my <= ry) {
            byMouse = 1;
        }
        if (!byKey && !byMouse)
            continue;
        if (byKey && !buttons[i].edit)
            bioskey(0);
        buttons[i].down = !buttons[i].down;
        if (!buttons[i].text || !buttons[i].limit) {
            HideMouse();
            ShowButton(win, i, buttons);
            ShowMouse();
        }
        while (LeftButton())
            ;
    edit_loop:
        if (buttons[i].text && buttons[i].limit > 0) {
            HideMouse();
            MouseEnabled = 0;
            strcpy(saved, buttons[i].text);
            TitleRect(bx + 9, by + 13, buttons[i].limit, 0,
                      &ex1, &ey1, &ex2, &ey2);
            LowerEdge(ex1, ey1, ex2, ey2, 4, 3);
            RaisedRim(ex1 - 5, ey1 - 4, ex2 + 5, ey2 + 4);
            ret = EditLine(bx + 9, by + 13, 3, 0, 0, 1,
                           buttons[i].text, buttons[i].limit,
                           1, 7, 0, 7, buttons[i].check,
                           buttons[i].help);
            RaiseEdge(ex1, ey1, ex2, ey2, 4, 3);
            SunkenRim(ex1 - 5, ey1 - 4, ex2 + 5, ey2 + 4);
            MouseEnabled = 1;
            switch (ret) {
            case 1:
                ShowMouse();
                return i;
            case 2:
                strcpy(buttons[i].text, saved);
                ShowMouse();
                return -1;
            case -3:
                strcpy(buttons[i].text, saved);
                ShowMouse();
                return i;
            case -1:
                if ((ret = NextButton(count, i, buttons)) != -1) {
                    buttons[i].down = 0;
                    ButtonRect(i = ret, win->x, win->y,
                               win->x + win->width - 1,
                               win->y + win->height - 1,
                               &bx, &by, buttons);
                    goto edit_loop;
                }
                break;
            case -2:
                if ((ret = PrevButton(count, i, buttons)) != -1) {
                    buttons[i].down = 0;
                    ButtonRect(i = ret, win->x, win->y,
                               win->x + win->width - 1,
                               win->y + win->height - 1,
                               &bx, &by, buttons);
                    goto edit_loop;
                }
                break;
            }
            ShowMouse();
        } else if (buttons[i].latch == 0) {
            buttons[i].down = !buttons[i].down;
            if (!buttons[i].text || !buttons[i].limit) {
                HideMouse();
                ShowButton(win, i, buttons);
                ShowMouse();
            }
        }
        if (buttons[i].action) {
            (*buttons[i].action)(i, buttons[i].down);
            return i;
        }
        return i;
    }
    return -1;
}
