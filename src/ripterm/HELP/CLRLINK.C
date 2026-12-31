/* Invert the current help link to clear its highlight. */

typedef struct {
    char topic[6];  /* Topic */
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
} Link;

extern int LinkCount;  /* Link count shared across routines */
extern Link *HelpLinks;  /* Help links shared across routines */
extern unsigned WorkBuf, WorkSeg;  /* Used together in ClearLink */
extern void setlinestyle(int, unsigned, int);
extern void setcolor(int);
extern void GetImage(int, int, int, int, unsigned, unsigned);
extern void putimage(int, int, unsigned, unsigned, int);

/* Invert the current help link to clear its highlight. Calls GetImage. */
void ClearLink(int i)
{
    setlinestyle(0, 0, 1);
    setcolor(3);
    if (LinkCount > 0) {
        GetImage(HelpLinks[i].left - 2, HelpLinks[i].top,
                 HelpLinks[i].right, HelpLinks[i].bottom - 1,
                 WorkBuf, WorkSeg);
        putimage(HelpLinks[i].left - 2, HelpLinks[i].top,
                 WorkBuf, WorkSeg, 4);
    }
}
