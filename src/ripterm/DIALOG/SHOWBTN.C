/* Draw a dialog button, icon control, text field, or static label. */

#include <stdlib.h>

#pragma option -a-

typedef struct {
    int x, y, width, height;  /* Origin and dimensions */
} Window;

typedef struct {
    int x, y, flags;  /* Horizontal and vertical position */
    int far *normal;  /* Normal */
    int far *pressed;  /* Pressed */
    int face, size;  /* Face, Storage size */
    char far *label;  /* Label */
    int limit;  /* Upper bound */
    char far *text;  /* Text buffer */
    char down, latch, color, active;  /* Down, Latch, Display color, Active */
    void (far *action)();  /* Action callback */
    unsigned char scan;  /* Scan code */
    int enter, edit, help;  /* Enter, Edit, Help */
    char spare[5];  /* Spare */
    int height, width;  /* Vertical extent, Horizontal extent */
    int (far *check)();  /* Check callback */
} DlgButton;

#pragma option -a.

extern char DialogTxtTilde[];  /* Display text for ShowButton */
extern char DialogFmtNothingShowButtonD[];  /* Format template for ShowButton */
extern char DialogTxtThereNothingShow[];  /* Display text for ShowButton */
extern int HotlabelValue2, HotlabelValue;  /* Used together in DrawLabel */
extern void far LabelColors();
extern void far DrawLabel();
extern void far PlainLabel();
extern int far CountChar(char far *, char);
extern void far line();
extern void far Message();
extern void far PaintLabel();
extern void far TitleRect();
extern void far DrawTitle();
extern void far putimage();
extern void far rectangle();
extern void far setcolor();
extern void far setlinestyle();
extern void far settextjustify();
extern void far settextstyle();
extern int far textheight();
extern int far textwidth();

/* Local call target for BCC. The object joiner resolves ButtonRect in its own module. */
void far ButtonRect() {}

/* Draw a dialog button, icon control, text field, or static label. */
void far ShowButton(Window far *win, int index, DlgButton far *buttons)
{
    int tx1, ty1, tx2, ty2;  /* Transmit 1, Ty 1, Transmit 2, Ty 2 */
    int bx, by, rx, ry, imgH, th;  /* Passed to putimage, By, Receive, Ry, Img h, Result from textheight */
    int lw, dy;  /* Result from textwidth, Passed to abs */

    ButtonRect(index, win->x, win->y, win->x + win->width - 1,
               win->y + win->height - 1, &bx, &by, buttons);
    if (buttons[index].active != 0) {
        if (buttons[index].normal) {
            rx = bx + buttons[index].normal[0] - 1;
            ry = by + buttons[index].normal[1] - 1;
            imgH = buttons[index].normal[1];
            if (buttons[index].down != 0) {
                if (buttons[index].pressed)
                    putimage(bx, by, buttons[index].pressed, 0);
                else
                    putimage(bx, by, buttons[index].normal, 4);
            } else {
                putimage(bx, by, buttons[index].normal, 0);
            }
            if (buttons[index].label) {
                settextstyle(0, 0, 0);
                settextjustify(0, 2);
                if (buttons[index].down != 0)
                    LabelColors(1, 9);
                else
                    LabelColors(0, 1);
                lw = textwidth(buttons[index].label);
                th = textheight(buttons[index].label);
                lw -= textwidth(DialogTxtTilde) *
                      CountChar(buttons[index].label, '~');
                dy = imgH - th;
                if (buttons[index].flags & 2) {
                    PlainLabel(bx - lw - 8,
                               dy < 0 ? by - abs(dy) / 2 + 1
                                      : by + abs(dy) / 2 + 1,
                               buttons[index].label);
                } else {
                    DrawLabel(bx - lw - 8,
                              dy < 0 ? by - abs(dy) / 2 + 1
                                     : by + abs(dy) / 2 + 1,
                              buttons[index].label);
                }
                LabelColors(0, 1);
            }
        } else if (buttons[index].label) {
            if (buttons[index].down != 0)
                LabelColors(14, 15);
            else
                LabelColors(0, 1);
            PaintLabel(bx, by, buttons[index].flags, buttons[index].label,
                       &rx, &ry, buttons[index].face, buttons[index].size,
                       7, 7, buttons[index].down);
            LabelColors(0, 1);
            if (buttons[index].enter && buttons[index].label &&
                buttons[index].label[0] != 0 && HotlabelValue &&
                HotlabelValue2) {
                setcolor(8);
                setlinestyle(4, 43690U, 1);
                if (buttons[index].face == 0) {
                    rectangle(HotlabelValue - 4, by + 5,
                              HotlabelValue2 + 1, ry - 5);
                } else {
                    rectangle(HotlabelValue - 4, by + 6,
                              HotlabelValue2 + 1, ry - 6);
                }
                setlinestyle(0, 0, 1);
            }
        } else if (buttons[index].text && buttons[index].limit > 0) {
            DrawTitle(bx + 9, by + 13, buttons[index].text,
                      buttons[index].limit, 0, 7);
            TitleRect(bx, by, buttons[index].limit, 0,
                      &tx1, &ty1, &tx2, &ty2);
            rx = tx2 + 12;
            ry = ty2 + 15;
        } else {
            Message(302, DialogFmtNothingShowButtonD, index);
        }
        if (buttons[index].color >= 0) {
            setcolor(buttons[index].color);
            rectangle(bx - 2, by - 1, ry + 2, ry + 1);
            line(bx - 1, by, bx - 1, ry);
            line(rx + 1, by, rx + 1, ry);
        }
        buttons[index].width = rx - bx + 1;
        buttons[index].height = ry - by + 1;
    } else if (buttons[index].label) {
        settextstyle(0, 0, 0);
        setcolor(buttons[index].color);
        settextjustify(0, 2);
        if (buttons[index].flags & 2)
            PlainLabel(bx, by, buttons[index].label);
        else
            DrawLabel(bx, by, buttons[index].label);
    } else {
        Message(303, DialogTxtThereNothingShow);
    }
}
