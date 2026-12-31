/* Free links. */

extern int LinkCount;  /* Link count shared across routines */
extern char far *HelpLinks;  /* Help links shared across routines */
extern int far farfree();

/* Free links. Calls farfree. */
void far FreeLinks(void)
{
    int i;

    i = 0;
    do {
        if ((*(long far *)(HelpLinks + (i * 14)))) {
            farfree((*(long far *)(HelpLinks + (i * 14))));
        }
        (*(long far *)(HelpLinks + (i * 14))) = 0L;
        i++;
    } while (i < 50);
    LinkCount = 0;
}
