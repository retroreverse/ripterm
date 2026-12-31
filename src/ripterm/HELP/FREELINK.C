/* Free links. */

extern int LinkCount;
extern char far *HelpLinks;
extern int far farfree();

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
