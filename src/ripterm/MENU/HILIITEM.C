/* Highlight a row of the pull-down menu. */

typedef struct {
    int value;  /* Working value */
    char rest[32];  /* Rest */
} MenuField;

extern MenuField DropLeft[], DropTop[], DropRight[];  /* Used together in CountLines */
extern unsigned HostBuffer, HostBufSeg;  /* Used together in CopyEntries */
extern int MenuHeight;  /* Menu height shared across routines */
extern void HideMouse(void), ShowMouse(void);
extern void putimage(int, int, unsigned, unsigned, int);
extern void GetImage(int, int, int, int, unsigned, unsigned);
extern void ShadeBox(int, int, int, int, int, int, int);
extern void rectangle(int, int, int, int), setcolor(int);

/* Highlight a row of the pull-down menu. Uses HideMouse and ShowMouse. */
int HiliteItem(int menu, int item, int raised)
{
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */

    left = DropLeft[menu].value + 2;
    top = DropTop[menu].value + (MenuHeight + 4) * item + 1;
    right = DropRight[menu].value - 1;
    bottom = DropTop[menu].value + (MenuHeight + 4) * (item + 1);
    HideMouse();
    if (!item) {
        GetImage(left + 1, top + 1, right - 2, bottom,
                 HostBuffer, HostBufSeg);
        putimage(left + 1, top + 1, HostBuffer, HostBufSeg, 4);
        if (raised)
            ShadeBox(left + 1, top + 1, right - 2, bottom, 15, 0, 7);
        else {
            setcolor(7);
            rectangle(left + 1, top + 1, right - 2, bottom);
        }
    } else {
        GetImage(left + 1, top, right - 2, bottom,
                 HostBuffer, HostBufSeg);
        putimage(left + 1, top, HostBuffer, HostBufSeg, 4);
        if (raised)
            ShadeBox(left + 1, top, right - 2, bottom, 15, 0, 7);
        else {
            setcolor(7);
            rectangle(left + 1, top, right - 2, bottom);
        }
    }
    ShowMouse();
    return 1;
}
