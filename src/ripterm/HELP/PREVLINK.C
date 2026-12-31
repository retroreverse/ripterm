/* Prev link. */

extern int LinkCount;
extern char far *HelpLinks;

int far PrevLink(int link)
{
    int i;

    i = link - 1;
    while (i >= 0) {
        if ((*(int far *)(HelpLinks + (i * 14) + 10)) <= (*(int far
            *)(HelpLinks + (link * 14) + 6)) && (*(int far *)(HelpLinks + (i
            * 14) + 8)) >= (*(int far *)(HelpLinks + (link * 14) + 8))) {
            return i;
        }
        i--;
    }
    i = link + 1;
    while (i < LinkCount) {
        if ((*(int far *)(HelpLinks + (i * 14) + 10)) <= (*(int far
            *)(HelpLinks + (link * 14) + 6)) && (*(int far *)(HelpLinks + (i
            * 14) + 8)) >= (*(int far *)(HelpLinks + (link * 14) + 8))) {
            return i;
        }
        i++;
    }
    return -1;
}
