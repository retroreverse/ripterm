/* Invert button. */

typedef struct {
    char head[8];  /* Queue head */
    unsigned int flags;  /* Option bits */
    char mid[6];  /* Mid */
    int group;  /* Group */
    char tail[54];  /* Queue tail */
} RipButton;

extern RipButton far *Buttons;  /* Buttons shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */

void far ApplyPen(void);
void far setcolor(int color);
void far setlinestyle(int style, unsigned pattern, int thickness);
void far setwritemode(int mode);

/* Local call target for BCC. The object joiner resolves MarkButton in its own module. */
void far MarkButton(RipButton far *button, int mode) {}

/* Invert button. Calls MarkButton and ApplyPen. */
void far InvertButton(int group)
{
    RipButton far *button;  /* Passed to MarkButton */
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
