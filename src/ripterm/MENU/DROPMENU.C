/* Restore the screen under a pull-down menu. */

typedef struct {
    int value;  /* Working value */
    char rest[32];  /* Rest */
} MenuField;

extern MenuField MenuImageSeg[], DropTop[], DropLeft[];  /* Used together in CountLines */
extern MenuField MenuRight[], MenuLeft[];  /* Used together in CountLines */
extern unsigned WorkBuf, WorkSeg, HostBuffer, HostBufSeg;  /* Used together in DropMenu */
extern int MenuHeight;  /* Menu height shared across routines */
extern void HideMouse(void), ShowMouse(void), FreeMouse(void);
extern void putimage(int, int, unsigned, unsigned, int);
extern void GetImage(int, int, int, int, unsigned, unsigned);

/* Restore the screen under a pull-down menu. Uses HideMouse and FreeMouse. */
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
