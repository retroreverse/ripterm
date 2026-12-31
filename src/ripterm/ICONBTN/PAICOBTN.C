/* Draw an icon button, its caption and hot key. */

typedef struct {
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
    unsigned flags;  /* Option bits */
    char data[5];  /* Payload */
    unsigned char hot;  /* Hot */
    char action[7];  /* Action code */
    char far *icon;  /* Icon */
    char reserved[4];  /* Reserved */
    int edge, light, fill, dark, accent, border, ink, shade;  /* Edge, Light, Fill, Dark, Accent, Border, Ink, Shade */
    int font, size;  /* Font, Storage size */
    char far *label;  /* Label */
    int justify;  /* Justify */
    unsigned style;  /* Style */
    char info[5];  /* Info */
    int x, y, keyX, keyY;  /* Origin and dimensions */
} Button;

extern Button far *Buttons;  /* Buttons shared across routines */
extern unsigned HostBuffer, HostBufSeg, WorkBuf, WorkSeg;  /* Used together in DropMenu */
extern char IconbtnTxtIcn[], IconbtnTxtHic[], IconbtnTxtButtonIcon[];  /* Used together in PaintIconButton */
extern char IconbtnTxtImageAreaTooLarge[];  /* Display text for PaintIconButton */
extern int CurrentChoice;  /* Current choice shared across routines */
extern char far *FindIcon(), far *strchr(), far *strstr();
extern long far filelength();
extern int far setmem(void far *, unsigned, char);
extern int far bar(), close(), JustifyLeft(), ColorText(), ButtonColor();
extern int far KeyClick(), ApplyPen(), CheckPath(), DrawBorder(), DrawLine();
extern int far MissingIcon(), GetImage(), Bevel(), line(), Message(), open();
extern int far putimage(), setcolor(), setfillstyle(), setlinestyle();
extern int far settextstyle(), sprintf(), textwidth(), toupper(), read();
extern char far *strcat(), far *strcpy(), far *strncpy(), far *strupr();

#define BTN Buttons[index]
#define FACE left + edge, top + edge, right - edge, bottom - edge
#define KEYWIDTH (BTN.font == 0 ? BTN.size : 1)

/* Draw an icon button, its caption and hot key. Uses ButtonColor and ApplyPen. */
void far PaintIconButton(int index, int down)
{
    int highlighted = 0;  /* Highlighted */
    int left, top, right, bottom, light, border, width, dark;  /* Passed to MissingIcon, Top, Right, Bottom, Result from ButtonColor, Result from textwidth */
    int fd, pressed;  /* Result from open, Pressed */
    unsigned length;  /* Result from filelength */
    char far *p, far *text, far *path, far *key;  /* Passed to textwidth, Result from FindIcon, Result from strchr */
    char name[256], temp[256];  /* Passed to strcpy */
    int edge, hot;  /* Edge, Result from toupper */

    left = BTN.left;
    top = BTN.top;
    right = BTN.right;
    bottom = BTN.bottom;
    edge = BTN.edge;
    if (BTN.flags & 2)
        pressed = down;
    else
        pressed = 0;
    setlinestyle(0, 0, 1);
    border = ButtonColor(BTN.border, down, 1);
    light = ButtonColor(BTN.light, down, 1);
    dark = ButtonColor(BTN.dark, down, 1);

    if (BTN.icon) {
        strcpy(name, BTN.icon);
        strupr(name);
        if (CheckPath(name))
            goto finish;

        /* try the highlighted icon first */
        if (down &&
            ((p = strstr(name, IconbtnTxtIcn)) || !strchr(name, '.')) &&
            (BTN.flags & 0x1000)) {
            if (!strchr(name, '.')) {
                strcpy(HostBuffer, HostBufSeg, name);
                strcat(name, IconbtnTxtHic);
                path = FindIcon(name);
                if ((fd = open(path, 0x8001)) == -1) {
                    strcpy(name, HostBuffer, HostBufSeg);
                    strcat(name, IconbtnTxtIcn);
                    path = FindIcon(name);
                } else
                    highlighted = 1;
            } else {
                sprintf(p, IconbtnTxtHic);
                path = FindIcon(name);
                if ((fd = open(path, 0x8001)) == -1) {
                    sprintf(p, IconbtnTxtIcn);
                    path = FindIcon(name);
                } else
                    highlighted = 1;
            }
        } else
            path = FindIcon(BTN.icon);
        if (!strchr(path, '.'))
            strcat(path, IconbtnTxtIcn);
        if (!highlighted && !(fd = open(path, 0x8001))) {
            MissingIcon(left, top, IconbtnTxtButtonIcon, path);
            goto finish;
        }

        if ((length = filelength(fd)) < 5)
            goto badIcon;
        if (length > 32000) {
            close(fd);
            KeyClick();
            Message(-1, IconbtnTxtImageAreaTooLarge);
            return;
        }
        if (read(fd, WorkBuf, WorkSeg, length) != length) {
        badIcon:
            close(fd);
            KeyClick();
            goto finish;
        }
        close(fd);
        if (down)
            putimage(left + edge, top + edge, WorkBuf, WorkSeg,
                     highlighted ? 0 : 4);
        else
            putimage(left + edge, top + edge, WorkBuf, WorkSeg, 0);
    } else if (BTN.flags & 1) {
        GetImage(FACE, WorkBuf, WorkSeg);
        putimage(left + edge, top + edge, WorkBuf, WorkSeg, 4);
    } else if (BTN.flags & 0x100) {
        setfillstyle(1, ButtonColor(BTN.fill, down, 1));
        bar(FACE);
    }
    if (BTN.flags & 8)
        DrawBorder(FACE, light, border);
    if (edge > 0) {
        Bevel(left + edge - 1, top + edge - 1, right - edge + 1,
              bottom - edge + 1, edge - 1, edge - 1, light, border, dark, 0);
        setcolor(light);
        line(left + edge, top + edge - 1, right - edge, top + edge - 1);
    }
    if (BTN.flags & 0x8000)
        DrawLine(FACE, border, dark, light);
    if (BTN.flags & 16)
        ;
    if (text = BTN.label) {
        settextstyle(BTN.font, 0, BTN.size);
        JustifyLeft();
        width = textwidth(text);
        if (BTN.flags & 32)
            ColorText(ButtonColor(BTN.shade, pressed, 1), BTN.x + 1, BTN.y + 1,
                      text);
        if ((BTN.style & 2) && BTN.hot > 0) {
            hot = BTN.hot;
            setmem(temp, 256, 0);
            strncpy(temp, text, 255);
            strupr(temp);
            hot = toupper(hot);
            if (key = strchr(temp, hot)) {
                if (temp == key) {
                    temp[0] = *text;
                    temp[1] = 0;
                    ColorText(ButtonColor(BTN.accent, pressed, 1), BTN.x,
                              BTN.y, temp);
                    ColorText(ButtonColor(BTN.ink, pressed, 1),
                              BTN.x + textwidth(temp), BTN.y, text + 1);
                } else {
                    setmem(temp, 256, 0);
                    strncpy(temp, text, (unsigned)(key - temp));
                    CurrentChoice = textwidth(temp);
                    ColorText(ButtonColor(BTN.ink, pressed, 1), BTN.x, BTN.y,
                              temp);
                    temp[0] = text[key - temp];
                    temp[1] = 0;
                    ColorText(ButtonColor(BTN.accent, pressed, 1),
                              BTN.x + CurrentChoice, BTN.y, temp);
                    CurrentChoice += textwidth(temp);
                    strcpy(temp, text + (key - temp) + 1);
                    if (temp[0] != 0)
                        ColorText(ButtonColor(BTN.ink, pressed, 1),
                                  BTN.x + CurrentChoice, BTN.y, temp);
                }
            } else
                ColorText(ButtonColor(BTN.ink, pressed, 1), BTN.x, BTN.y,
                          text);
        } else
            ColorText(ButtonColor(BTN.ink, pressed, 1), BTN.x, BTN.y, text);

        /* underline the hot key */
        if (BTN.hot > 0 && (BTN.flags & 0x800)) {
            hot = BTN.hot;
            setmem(temp, 256, 0);
            strncpy(temp, text, 255);
            strupr(temp);
            hot = toupper(hot);
            if (p = strchr(temp, hot)) {
                hot = p - temp;
                setmem(temp, 256, 0);
                if (!hot) {
                    temp[0] = *text;
                    width = textwidth(temp);
                } else if (hot < 255) {
                    strncpy(temp, text, hot);
                    textwidth(temp);
                    temp[0] = text[hot];
                    temp[1] = 0;
                    width = textwidth(temp);
                }
                if (BTN.flags & 32) {
                    setcolor(ButtonColor(BTN.shade, down, 1));
                    line(BTN.keyX + 1, BTN.keyY + 1,
                         BTN.keyX + width - KEYWIDTH, BTN.keyY + 1);
                }
                setcolor(ButtonColor(BTN.accent, down, 1));
                line(BTN.keyX, BTN.keyY, BTN.keyX + width - 1 - KEYWIDTH,
                     BTN.keyY);
            }
        }
    }
finish:
    ApplyPen();
}
