/* Invert the current help link to clear its highlight. */

typedef struct {
    char topic[6];
    int left, top, right, bottom;
} Link;

extern int LinkCount;
extern Link *HelpLinks;
extern unsigned WorkBuf, WorkSeg;
extern void setlinestyle(int, unsigned, int);
extern void setcolor(int);
extern void GetImage(int, int, int, int, unsigned, unsigned);
extern void putimage(int, int, unsigned, unsigned, int);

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
