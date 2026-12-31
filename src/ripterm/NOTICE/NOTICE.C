/* Status pop up. */

extern char NoticeFmtS[];  /* Format template for Notice */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far settextjustify();
extern int far settextstyle();
extern int far sprintf();
extern int far strlen();
extern int far WarningBell();
extern int far ShowMouse();
extern int far HideMouse();
extern long far OpenWindow();
extern int far PaintEntry();

/* Determine the notice. Uses OpenWindow and ShowMouse. */
long far Notice(long data, int count, int limit, int mode, int flags, long
    offset, long offset2)
{
    int value, pos;  /* Current position */
    long result;  /* Result from OpenWindow */
    int length;  /* Result from strlen */
    int temp;
    int length2;  /* Result from strlen */
    char buf[128];  /* Passed to sprintf */
    char buf2[128];  /* Passed to sprintf */

    (*(char *)buf) = 0;
    (*(char *)buf2) = 0;
    if (offset) {
        sprintf(buf, NoticeFmtS, offset);
    }
    if (offset2) {
        sprintf(buf2, NoticeFmtS, offset2);
    }
    length = strlen(buf);
    length2 = strlen(buf2);
    value = ((temp = (length > length2 ? length : length2)) + 8) * EditWidth;
    pos = (length2 ? 7 : 5) * EditHeight;
    if (mode == (-1)) {
        mode = (MaxX - value) / 2;
    }
    if (flags == (-1)) {
        flags = (MaxY - pos) / 2;
    }
    if (!(result = OpenWindow(mode - 7, flags - 6, value + 14, pos + 12, data,
        13))) {
        WarningBell();
        return 0L;
    }
    HideMouse();
    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    if (length) {
        PaintEntry(mode + ((((temp - length) / 2) + 4) * EditWidth), (flags +
            (EditHeight << 1)) + 3, count, (*(int *)((char *)&data + 2)), buf);
    }
    if (length2) {
        PaintEntry(mode + ((((temp - length2) / 2) + 4) * EditWidth), (flags
            + (EditHeight << 2)) + 7, limit, (*(int *)((char *)&data + 2)),
            buf2);
    }
    ShowMouse();
    return result;
}
