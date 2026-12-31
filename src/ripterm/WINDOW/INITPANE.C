/* Init panes. */

extern long PaneSize;  /* Pane size shared across routines */
extern int far strcpy();
extern long far TempName();

/* Local call target for BCC. The object joiner resolves SplitPanes in its own module. */
int far SplitPanes() { }
/* Local call target for BCC. The object joiner resolves SizePanes in its own module. */
int far SizePanes() { }
/* Local call target for BCC. The object joiner resolves AllocPanes in its own module. */
int far AllocPanes() { }

/* Initialize panes. Uses SplitPanes and TempName. */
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
