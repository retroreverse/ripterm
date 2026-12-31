/* Init panes. */

extern long PaneSize;
extern int far strcpy();
extern long far TempName();

int far SplitPanes() { }
int far SizePanes() { }
int far AllocPanes() { }

int far InitPanes(char far *window)
{
    SplitPanes(window);
    if (!(SizePanes(window))) {
        PaneSize = 0L;
        return 0;
    }
    if (!(AllocPanes(window))) {
        strcpy(window + 62, TempName());
        (*(int far *)(window + 60)) |= 16;
        PaneSize = 0L;
    }
    return 1;
}
