/* Invert button. */

typedef struct {
    char head[8];
    unsigned int flags;
    char mid[6];
    int group;
    char tail[0x36];
} RipButton;

extern RipButton far *Buttons;
extern unsigned char ButtonCount;

void far ApplyPen(void);
void far setcolor(int color);
void far setlinestyle(int style, unsigned pattern, int thickness);
void far setwritemode(int mode);

void far MarkButton(RipButton far *button, int mode) {}

void far InvertButton(int group)
{
    RipButton far *button;
    int idx;

    setwritemode(1);
    setcolor(14);
    setlinestyle(1, 0, 1);
    for (idx = 0; idx < ButtonCount; idx++) {
        button = &Buttons[idx];
        if (group == -1) {
            if (button->flags & 0x4000)
                MarkButton(button, 1);
        } else if (button->group == group && (button->flags & 0x4000)) {
            MarkButton(button, 1);
        }
    }
    ApplyPen();
}
