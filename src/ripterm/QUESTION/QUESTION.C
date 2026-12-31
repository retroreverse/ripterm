/* Offer two replies and wait for a key or a mouse click. */

#include "RIPTYPES.H"

extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far bioskey();
extern int far outtextxy();
extern int far setcolor();
extern int far setmem(char far *, int, char);
extern int far settextjustify();
extern int far settextstyle();
extern int far strlen();
extern int far textwidth();
extern int far RaisedBox();
extern int far WarningBell();
extern int far CallHelp();
extern int far HelpKey();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far CloseWindow();
typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;
extern Window far *OpenWindow();
extern int far DoDialog();
extern int far ShowButtons();
extern int far LabelSize();

/* Offer two replies and wait for a key or a mouse click. Uses LabelSize and CloseWindow. */
int far Question(int x, int y, char far *prompt, char far *first,
                 char far *second, char firstKey, char secondKey, int choice,
                 int help)
{
    int length, width, answer, gap, labelX, key;  /* length, width, answer, gap, label x, key */
    Window far *window;  /* Result from OpenWindow */
    int height;  /* Vertical extent */
    int mouseX, mouseY;  /* Passed to GetMouse, Mouse y */
    int left;  /* Left */
    int right;  /* Right */
    int firstWidth;  /* First width */
    int secondWidth;  /* Second width */
    int pressed;  /* Pressed */
    int top;  /* Top */
    int labelWidth;  /* Result from textwidth */
    DialogButton buttons[2];  /* Buttons */

    setmem((char far *)buttons, sizeof(buttons), (char)0);
    LabelSize(first, 0, 1, 0L, (char far *)&firstWidth);
    LabelSize(second, 0, 1, 0L, (char far *)&secondWidth);
    if ((length = strlen(prompt)) < 20) {
        length = 20;
    }
    width = (length + 8) * EditWidth;
    height = EditHeight * 12;
    if (((firstWidth + secondWidth) + 60) > width) {
        width = firstWidth;
        width += secondWidth;
        width += 60;
    }
    if (!(window =
              OpenWindow(x - 7, y - 6, width + 14, height + 12, 7, 7, 13))) {
        WarningBell();
        return 0;
    }
    HideMouse();
    RaisedBox(window->x + 13, window->y + 10, (window->x + window->width) - 14,
              (window->y + window->height) - 11);
    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    setcolor(0);
    outtextxy(labelX = window->x + (window->width - textwidth(prompt)) / 2,
              top = window->y + 38, prompt);
    labelWidth = textwidth(prompt);
    RaisedBox(labelX - 10, top - 14, (labelX + labelWidth) + 10, top + 4);
    gap = (width - firstWidth - secondWidth) / 3;
    left = gap + 7;
    right = width - secondWidth - gap + 4;
    buttons[0].field.head.pos.x = left;
    buttons[1].field.head.pos.x = right;
    buttons[0].field.label = first;
    buttons[1].field.label = second;
    buttons[0].state.key.scan = firstKey;
    buttons[1].state.key.scan = secondKey;
    buttons[0].field.head.pos.y = buttons[1].field.head.pos.y = -39;
    buttons[0].field.head.face = buttons[1].field.head.face = 0;
    buttons[0].field.head.size = buttons[1].field.head.size = 1;
    buttons[0].state.key.active = buttons[1].state.key.active = 1;
    buttons[0].state.key.color = buttons[1].state.key.color = -1;
    buttons[0].state.edit.help = buttons[1].state.edit.help = -1;
    if (!choice) {
        buttons[0].state.edit.enter = 1;
    } else {
        if (choice == 1) {
            buttons[1].state.edit.enter = 1;
        }
    }
    ShowButtons(window, 2, buttons);
    ShowMouse();
    for (;;) {
        key = 0;
        if (!(pressed = (GetMouse(&mouseX, &mouseY)) & 1)) {
            if (((bioskey(1)) & 255) == 27) {
                bioskey(0);
            cancel:
                answer = -1;
                break;
            }
            if (HelpKey()) {
                if (help) {
                    CallHelp(help);
                    continue;
                }
                WarningBell();
                continue;
            }
            key = bioskey(1);
            mouseX = -1;
            mouseY = -1;
        }
        if (mouseX == -1 || pressed) {
            answer = DoDialog(window, mouseX, mouseY, 2, buttons);
            if (answer >= 0 && answer <= 1) {
                break;
            }
        }
        if (key && bioskey(1)) {
            bioskey(0);
            if ((key & 255) == 27) {
                goto cancel;
            }
            if ((key >> 8) == 59) {
                if (help) {
                    CallHelp(help);
                } else {
                    WarningBell();
                }
            }
        }
    }
    CloseWindow(window);
    return answer;
}
