/* Restore the screen under a pull-down menu. */

typedef struct {
    int value;
    char rest[32];
} MenuField;

extern MenuField MenuImageSeg[], DropTop[], DropLeft[];
extern MenuField MenuRight[], MenuLeft[];
extern unsigned WorkBuf, WorkSeg, HostBuffer, HostBufSeg;
extern int MenuHeight;
extern void HideMouse(void), ShowMouse(void), FreeMouse(void);
extern void putimage(int, int, unsigned, unsigned, int);
extern void GetImage(int, int, int, int, unsigned, unsigned);

int DropMenu(int menu, int highlight)
{
    HideMouse();
    if (MenuImageSeg[menu].value) {
        putimage(DropLeft[menu].value, DropTop[menu].value,
                 WorkBuf, WorkSeg, 0);
        MenuImageSeg[menu].value = 0;
    }
    if (highlight) {
        GetImage(MenuLeft[menu].value, 0, MenuRight[menu].value,
                 MenuHeight + 7, HostBuffer, HostBufSeg);
        putimage(MenuLeft[menu].value, 0, HostBuffer, HostBufSeg, 4);
    }
    ShowMouse();
    FreeMouse();
    return 1;
}
