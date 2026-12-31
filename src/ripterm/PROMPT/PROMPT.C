/* Open a prompt and edit the reply. */

extern char PromptTxtW[];  /* Display text for Prompt */
extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far setcolor();
extern int far settextjustify();
extern int far settextstyle();
extern int far strlen();
extern int far textheight();
extern int far textwidth();
extern int far RaisedBox();
extern int far WarningBell();
extern int far RaiseEdge();
extern int far ShowMouse();
extern int far HideMouse();
extern int far SunkenRim();
extern int far CloseWindow();
extern long far OpenWindow();
extern int far EditLine();
extern int far PaintEntry();

/* Open a prompt and edit the reply. Uses OpenWindow and ShowMouse. */
int far Prompt(int x, int y, long reply, int limit, char far *prompt,
               int flags)
{
    int left;  /* Left */
    char far *window;  /* Result from OpenWindow */
    int width;  /* Horizontal extent */
    int height;  /* Vertical extent */
    int half;  /* Half */
    int top;  /* Top */
    int right;  /* Right */
    int bottom;  /* Bottom */
    int labelX;  /* Label x */
    int labelY;  /* Label y */
    int result;  /* Result from EditLine */

    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    half = EditWidth / 2;
    if (prompt && (*(char far *)prompt) != 0) {
        height = (textheight(prompt)) * 7;
        if (((unsigned)(strlen(prompt))) < ((unsigned)limit)) {
            width = (limit + 8) * EditWidth;
        } else {
            width = (textwidth(prompt)) + (EditWidth << 3);
        }
    } else {
        height = (textheight(PromptTxtW)) * 3;
        width = (limit + 7) * EditWidth;
    }
    if (!(window = (char far *)OpenWindow(x - 7, y - 6, width + 14,
                                          height + 12, 7, 7, 13))) {
        WarningBell();
        return 0;
    }
    HideMouse();
    RaisedBox((*(int far *)window) + 12, (*(int far *)(window + 2)) + 9,
              ((*(int far *)window) + (*(int far *)(window + 4))) - 13,
              ((*(int far *)(window + 2)) + (*(int far *)(window + 6))) - 10);
    if (prompt && (*(char far *)prompt) != 0) {
        labelX = x + ((width - (textwidth(prompt))) / 2);
        labelY = (y + (((textheight(prompt)) * 5) / 2)) - 4;
        PaintEntry(labelX - half, labelY, 0, 7, prompt);
    }
    left = x + (width - EditWidth * limit) / 2;
    top = (y + height) - ((EditHeight * 3) / 2);
    right = (left + (EditWidth * limit)) + 10;
    bottom = (top + EditHeight) + 7;
    setcolor(0);
    RaiseEdge(((left - 6) - half) + 1, (top - EditHeight) - 7,
              (right - half) + 2, bottom - 16, 4, 3);
    SunkenRim(((left - 6) - half) - 3, (top - EditHeight) - 10,
              (right - half) + 6, bottom - 13);
    result = EditLine(left - half, top - 5, 3, 0, 0, 1, reply, limit, 0, 7, 0,
                      7, 0L, flags);
    CloseWindow(window);
    ShowMouse();
    return (result == 2 ? 0 : 1);
}
