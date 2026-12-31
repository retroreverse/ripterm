/* New window. */

extern long AllocHook;
extern int far farfree();
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern long far TempName();
extern int far SplitPanes();
extern int far SizePanes();
extern int far InitPanes();

long far NewWindow(int start, int corner, int flags, int title, int flags2,
    int size, int option)
{
    char far *cursor;

    if ((cursor = (char far *)((long (far *)())AllocHook)(75))) {
        setmem(cursor, 75, (char)0);
        (*(int far *)cursor) = start;
        (*(int far *)(cursor + 2)) = corner;
        (*(int far *)(cursor + 6)) = title;
        (*(int far *)(cursor + 4)) = flags;
        (*(int far *)(cursor + 8)) = flags2;
        (*(int far *)(cursor + 10)) = size;
        (*(int far *)(cursor + 60)) = option;
        if (!((*(int far *)(cursor + 60)) & 2)) {
            if ((*(int far *)(cursor + 60)) & 16) {
                SplitPanes(cursor);
                SizePanes(cursor);
                strcpy(cursor + 62, TempName());
            } else {
                if (!(InitPanes(cursor))) {
                    if (cursor) {
                        farfree(cursor);
                    }
                    return 0L;
                }
            }
        }
    }
    return cursor;
}
