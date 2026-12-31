/* Mouse menu. */

extern char MenuTitles[];  /* Menu titles shared across routines */
extern char DropLeft[];  /* Drop left shared across routines */
extern char DropRight[];  /* Drop right shared across routines */
extern char DropBottom[];  /* Drop bottom shared across routines */
extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int MenuHeight;  /* Menu height shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far getx();
extern int far gety();
extern int far moveto();
extern int far outtext();
extern int far putimage();
extern int far setcolor();
extern int far settextjustify();
extern int far setviewport();
extern int far textwidth();
extern int far FullMouse();
extern int far SystemFace();
extern int far ShadeBox();
extern int far GetImage();
extern int far LimitMouse();
extern int far FreeMouse();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far HiliteItem();
extern int far ItemAt();
extern int far MenuAt();
extern int far PullDown();
extern int far DropMenu();
extern int far MenuBar();

/* Run the mouse menu. Uses HideMouse and FullMouse. */
int far MouseMenu(char far *menu, char far *item)
{
    int i, pos;  /* Result from getx */
    int temp;
    int temp2;
    int temp3;
    int temp4;
    int temp5;
    int result;  /* Value returned to the caller */
    int temp6;
    int length;  /* Data length */
    long offset;  /* Displacement */

    result = 0;
    offset = -1L;
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    HideMouse();
    GetImage(0, 0, MaxX, MenuHeight + 8, MessageBuf);
    MenuBar();
    HideMouse();
    setcolor(0);
    SystemFace();
    settextjustify(0, 0);
    moveto(0, MenuHeight + 5);
    temp6 = gety();
    i = 0;
    do {
        pos = getx();
        outtext((*(long *)&MenuTitles[i * 34]));
        length = (pos + (textwidth((*(long *)&MenuTitles[i * 34])))) - 1;
        ShadeBox(pos, 0, length, temp6 + 2, 8, 15, 7);
        setcolor(0);
        i++;
    } while (i < 7);
    ShadeBox(length + 1, 0, MaxX, temp6 + 2, 8, 15, 7);
    ShowMouse();
    while ((GetMouse((char far *)&temp2, (char far *)&temp3)) & 2) {
        i = MenuAt(temp2, temp3);
        if (i != (-1)) {
            temp4 = 0;
            PullDown(i, 1);
            for (;;) {
                pos = -1;
                goto check;
            resume:;
                temp = MenuAt(temp2, temp3);
                if (i != temp) {
                    break;
                }
                (*(int *)((char *)&offset + 2)) = -1;
                FreeMouse();
                if (pos >= 0) {
                    HiliteItem(i, pos, 0);
                }
                pos = -1;
                goto check;
            }
            if (temp == (-1)) {
                temp5 = ItemAt(i, temp2, temp3);
                if (temp5 == (-2)) {
                    LimitMouse((*(int *)&DropLeft[i * 34]) + 3, 0, (*(int
                        *)&DropRight[i * 34]) - 3, (*(int *)&DropBottom[i *
                        34]) - 3);
                    if (pos >= 0) {
                        HiliteItem(i, pos, 0);
                        pos = -1;
                    }
                    offset = -1L;
                    goto check;
                }
                if (temp5 >= 0) {
                    LimitMouse((*(int *)&DropLeft[i * 34]) + 3, 0, (*(int
                        *)&DropRight[i * 34]) - 3, (*(int *)&DropBottom[i *
                        34]) - 3);
                    if (temp5 != pos) {
                        if (pos >= 0) {
                            HiliteItem(i, pos, 0);
                        }
                        HiliteItem(i, temp5, 1);
                        pos = temp5;
                    }
                    (*(int *)((char *)&offset + 2)) = i;
                    (*(int *)(char *)&offset) = temp5;
                    goto check;
                }
                if (temp5 != (-1)) {
                    goto check;
                }
                if (pos >= 0) {
                    HiliteItem(i, pos, 0);
                }
                FreeMouse();
                temp4 = 1;
                offset = -1L;
            } else {
                if (i != temp) {
                    FreeMouse();
                    pos = -1;
                    DropMenu(i, 1);
                    PullDown(temp, 1);
                    i = temp;
                }
            check:;
                if ((GetMouse((char far *)&temp2, (char far *)&temp3)) & 2) {
                    goto resume;
                }
            }
            DropMenu(i, 1);
            if (!temp4) {
                break;
            }
        }
    }
    HideMouse();
    putimage(0, 0, MessageBuf, 0);
    ShowMouse();
    FullMouse();
    if ((*(int *)((char *)&offset + 2)) != (-1) && (*(int *)(char *)&offset)
        != (-1)) {
        (*(int far *)menu) = (*(int *)((char *)&offset + 2));
        (*(int far *)item) = (*(int *)(char *)&offset);
        result = 1;
    }
    return result;
}
