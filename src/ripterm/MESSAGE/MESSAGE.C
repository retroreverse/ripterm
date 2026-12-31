/* Show a message with an optional help button. */

#include "RIPTYPES.H"

extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far bioskey();
extern int far outtextxy();
extern int far setcolor();
extern int far setmem(char far *, int, char);
extern int far settextjustify();
extern int far settextstyle();
extern unsigned far strlen();
extern int far textwidth();
extern int far RaisedBox();
extern int far WarningBell();
extern int far CallHelp();
extern int far HelpKey();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far CloseWindow();
extern long far OpenWindow();
extern int far DoDialog();
extern int far ShowButtons();
extern int far LabelSize();

#include <stdarg.h>

extern int MaxX, MaxY;  /* Used together in AsciiStatus */
extern char MessageTxtOk[], MessageTxtHelp[];  /* Used together in Message */
extern int far vsprintf();

/* Show a message with an optional help button. Uses LabelSize and CloseWindow. */
void far Message(int help, char far *format, ...)
{
    char far *window;  /* Result from OpenWindow */
    int x, y, mouseX, mouseY;  /* Passed to GetMouse, Mouse y */
    int right, okWidth, helpWidth, pressed;  /* Right, Ok width, Help width, Pressed */
    char far *ok = MessageTxtOk;  /* Local copy of MessageTxtOk */
    char far *more = MessageTxtHelp;  /* Local copy of MessageTxtHelp */
    va_list args;
    int labelWidth;  /* Result from textwidth */
    volatile int top;  /* Top */
    DialogButton buttons[2];  /* Buttons */
    char prompt[80];  /* Passed to vsprintf */
    int length, width, height, left, gap, labelX, key, answer;  /* length, width, height, left, gap, label x, key, answer */

    va_start(args, format);
    vsprintf(prompt, format, args);
    va_end(args);
    if (strlen(prompt) > 60)
        prompt[60] = 0;
    setmem((char far *)buttons, sizeof(buttons), 0);
    LabelSize(ok, 0, 1, 0L, &okWidth);
    LabelSize(more, 0, 1, 0L, &helpWidth);
    if ((length = strlen(prompt)) < 20)
        length = 20;
    width = (length + 8) * EditWidth;
    height = EditHeight * 12;
    x = (MaxX - (width + 14)) / 2;
    y = (MaxY - (height + 12)) / 2;
    if (help != -1) {
        if (okWidth + helpWidth + 60 > width)
            width = okWidth + helpWidth + 60;
    } else if (okWidth + 40 > width)
        width = okWidth + 40;
    if (!(window = (char far *)OpenWindow(x - 7, y - 6, width + 14,
                                          height + 12, 7, 7, 13))) {
        WarningBell();
        return;
    }
    HideMouse();
    RaisedBox((*(int far *)window) + 13, (*(int far *)(window + 2)) + 10,
              ((*(int far *)window) + (*(int far *)(window + 4))) - 14,
              ((*(int far *)(window + 2)) + (*(int far *)(window + 6))) - 11);
    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    setcolor(0);
    labelWidth = textwidth(prompt);
    outtextxy(labelX = (*(int far *)window) +
                       ((*(int far *)(window + 4)) - textwidth(prompt)) / 2,
              top = (*(int far *)(window + 2)) + 38, prompt);

    RaisedBox(labelX - 10, top - 14, (labelX + labelWidth) + 10, top + 4);
    if (help == -1) {
        gap = (width - okWidth) / 2;
        left = gap + 7;
        buttons[0].field.head.pos.x = left;
        buttons[0].field.label = ok;
        buttons[0].state.key.scan = 24;
        buttons[0].field.head.pos.y = -39;
        buttons[0].field.head.face = 0;
        buttons[0].field.head.size = 1;
        buttons[0].state.key.active = 1;
        buttons[0].state.key.color = -1;
        buttons[0].state.edit.help = -1;
        buttons[0].state.edit.enter = 1;
        ShowButtons(window, 1, buttons);
    } else {
        gap = (width - okWidth - helpWidth) / 3;
        left = gap + 7;
        right = width - helpWidth - gap + 4;
        buttons[0].field.head.pos.x = left;
        buttons[0].field.label = ok;
        buttons[0].state.key.scan = 24;
        buttons[0].field.head.pos.y = -39;
        buttons[0].field.head.face = 0;
        buttons[0].field.head.size = 1;
        buttons[0].state.key.active = 1;
        buttons[0].state.key.color = -1;
        buttons[0].state.edit.help = -1;
        buttons[0].state.edit.enter = 1;
        buttons[1].field.head.pos.x = right;
        buttons[1].field.label = more;
        buttons[1].state.key.scan = 35;
        buttons[1].field.head.pos.y = -39;
        buttons[1].field.head.face = 0;
        buttons[1].field.head.size = 1;
        buttons[1].state.key.active = 1;
        buttons[1].state.key.color = -1;
        buttons[1].state.edit.help = -1;
        ShowButtons(window, 2, buttons);
    }
    ShowMouse();
    for (;;) {
        key = 0;
        if (!(pressed = (GetMouse(&mouseX, &mouseY)) & 1)) {
            if (((bioskey(1)) & 255) == 27) {
                bioskey(0);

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
                if (answer != 1)
                    break;
                if (help)
                    CallHelp(help);
                else
                    WarningBell();
            }
        }
        if (key && bioskey(1)) {
            bioskey(0);
            if ((key & 255) == 27) {
                break;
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
}
