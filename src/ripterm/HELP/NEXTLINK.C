/* Next link. */

extern int LinkCount;  /* Link count shared across routines */
extern char far *HelpLinks;  /* Help links shared across routines */

/* Link next. Called by ShowHelp. */
int far NextLink(int link)
{
    int i;

    i = link + 1;
    while (i < LinkCount) {
        if (i != link && (*(int far *)(HelpLinks + (i * 14) + 6)) >= (*(int
            far *)(HelpLinks + (link * 14) + 10)) && (*(int far *)(HelpLinks
            + (i * 14) + 8)) >= (*(int far *)(HelpLinks + (link * 14) + 8))) {
            return i;
        }
        i++;
    }
    i = link - 1;
    while (i >= 0) {
        if (i != link && (*(int far *)(HelpLinks + (i * 14) + 6)) >= (*(int
            far *)(HelpLinks + (link * 14) + 10)) && (*(int far *)(HelpLinks
            + (i * 14) + 8)) >= (*(int far *)(HelpLinks + (link * 14) + 8))) {
            return i;
        }
        i--;
    }
    return -1;
}
