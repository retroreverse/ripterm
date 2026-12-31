/* Pull down. */

extern char ButtonImagePart8[];
extern char MenuCount[];
extern char MenuItems[];
extern char MenuWidth[];
extern char MenuLeft[];
extern char MenuRight[];
extern char MenuImage[];
extern char MenuImageSeg[];
extern char DropLeft[];
extern char DropTop[];
extern char DropRight[];
extern char DropBottom[];
extern char MenuValue[];
extern int PenColor;
extern int FillColor;
extern int FillStyle;
extern long HostBuffer;
extern char MenuTxtBlank[];
extern long WorkBuf;
extern int MenuCharWidth;
extern int MenuHeight;
extern int far bar();
extern int far imagesize();
extern int far line();
extern int far moveto();
extern int far outtext();
extern int far outtextxy();
extern int far putimage();
extern int far setcolor();
extern int far setfillstyle();
extern int far setwritemode();
extern long far strchr();
extern int far WarningBell();
extern int far GetImage();
extern int far LimitMouse();
extern int far ShowMouse();
extern int far HideMouse();

int far PullDown(int menu, int item)
{
    int value, pos;
    int temp;
    long offset;
    int temp2;
    int temp3;
    int temp4;
    char far *cursor;

    temp4 = 0;
    HideMouse();
    if (item) {
        GetImage((*(int *)&MenuLeft[menu * 34]), 0, (*(int *)&MenuRight[menu
            * 34]), MenuHeight + 7, HostBuffer);
        putimage((*(int *)&MenuLeft[menu * 34]), 0, HostBuffer, 4);
    }
    ShowMouse();
    if ((*(int *)&MenuImage[menu * 34]) > 0) {
        value = (*(int *)&DropLeft[menu * 34]);
        pos = (*(int *)&DropTop[menu * 34]);
        (*(int *)((char *)&offset + 2)) = (*(int *)&DropRight[menu * 34]);
        (*(int *)(char *)&offset) = (*(int *)&DropBottom[menu * 34]);
        (*(int *)&MenuValue[menu * 34]) = imagesize(value, pos, (*(int
            *)((char *)&offset + 2)), (*(int *)(char *)&offset));
        if ((*(unsigned int *)&MenuValue[menu * 34]) > 32767) {
            WarningBell();
            return 0;
        }
        HideMouse();
        GetImage(value, pos, (*(int *)((char *)&offset + 2)), (*(int *)(char
            *)&offset), WorkBuf);
        setcolor(0);
        setwritemode(0);
        temp2 = FillStyle;
        temp3 = FillColor;
        FillStyle = 1;
        FillColor = 7;
        setfillstyle(1, 7);
        bar(value, pos, (*(int *)((char *)&offset + 2)), (*(int *)(char
            *)&offset));
        setcolor(15);
        line(value + 1, pos + 1, (*(int *)((char *)&offset + 2)) - 1, pos + 1);
        line(value, pos + 1, value, (*(int *)(char *)&offset) - 1);
        line(value + 1, pos + 2, value + 1, (*(int *)(char *)&offset) - 2);
        line(value + 2, pos + 3, value + 2, (*(int *)(char *)&offset) - 3);
        setcolor(8);
        line(value + 1, pos, (*(int *)((char *)&offset + 2)) - 1, pos);
        line((*(int *)((char *)&offset + 2)), pos + 1, (*(int *)((char
            *)&offset + 2)), (*(int *)(char *)&offset) - 1);
        line((*(int *)((char *)&offset + 2)) - 1, pos + 2, (*(int *)((char
            *)&offset + 2)) - 1, (*(int *)(char *)&offset) - 2);
        line((*(int *)((char *)&offset + 2)) - 2, pos + 2, (*(int *)((char
            *)&offset + 2)) - 2, (*(int *)(char *)&offset) - 3);
        line(value + 2, (*(int *)(char *)&offset) - 2, (*(int *)((char
            *)&offset + 2)) - 2, (*(int *)(char *)&offset) - 2);
        line(value + 1, (*(int *)(char *)&offset) - 1, (*(int *)((char
            *)&offset + 2)) - 1, (*(int *)(char *)&offset) - 1);
        line(value, offset, (*(int *)(char *)&offset));
        setcolor(7);
        line(value, pos, value + 2, pos + 2);
        line((*(int *)((char *)&offset + 2)), pos, (*(int *)((char *)&offset
            + 2)) - 2, pos + 2);
        line(value, (*(int *)(char *)&offset), value + 2, (*(int *)(char
            *)&offset) - 2);
        line((*(int *)((char *)&offset + 2)), (*(int *)(char *)&offset),
            (*(int *)((char *)&offset + 2)) - 2, (*(int *)(char *)&offset) -
            2);
        FillStyle = temp2;
        FillColor = temp3;
        temp = 0;
        for (; (*(int *)&MenuCount[menu * 34]) > temp; temp++) {
            if ((*(int *)&MenuWidth[menu * 34])) {
                setcolor(8);
                if ((*(int far *)((*(char far * *)&MenuItems[menu * 34]) +
                    (temp * 12) + 8))) {
                    outtextxy(value + 5, (pos + ((temp + 1) * (MenuHeight +
                        4))) - 1, MenuTxtBlank);
                    putimage(value + 6, (pos + ((temp + 1) * (MenuHeight +
                        4))) - 10, ButtonImagePart8, 0);
                } else {
                    outtextxy(value + 5, (pos + ((temp + 1) * (MenuHeight +
                        4))) - 1, MenuTxtBlank);
                }
                temp4 = MenuCharWidth << 1;
            }
            setcolor(((*(int far *)((*(char far * *)&MenuItems[menu * 34]) +
                (temp * 12) + 6)) ? 1 : ((*(int far *)((*(char far *
                *)&MenuItems[menu * 34]) + (temp * 12) + 4)) ? 8 : 0)));
            if ((*(long far *)((*(char far * *)&MenuItems[menu * 34]) + (temp
                * 12)))) {
                cursor = (char far *)strchr((*(long far *)((*(char far *
                    *)&MenuItems[menu * 34]) + (temp * 12))), 126);
                if (cursor) {
                    (*(char far *)cursor) = 0;
                    moveto((value + temp4) + 5, (pos + ((temp + 1) *
                        (MenuHeight + 4))) - 1);
                    outtext((*(long far *)((*(char far * *)&MenuItems[menu *
                        34]) + (temp * 12))));
                    (*(char far *)cursor) = 126;
                    setcolor(((*(int far *)((*(char far * *)&MenuItems[menu *
                        34]) + (temp * 12) + 4)) ? 8 : 1));
                    outtext(cursor + 1);
                    continue;
                }
                outtextxy((value + temp4) + 5, (pos + ((temp + 1) *
                    (MenuHeight + 4))) - 1, (*(long far *)((*(char far *
                    *)&MenuItems[menu * 34]) + (temp * 12))));
            } else {
                setcolor(8);
                line(value + 2, (pos + ((temp + 1) * (MenuHeight + 4))) - 4,
                    (*(int *)((char *)&offset + 2)) - 2, (pos + ((temp + 1) *
                    (MenuHeight + 4))) - 4);
                setcolor(15);
                line(value + 2, (pos + ((temp + 1) * (MenuHeight + 4))) - 3,
                    (*(int *)((char *)&offset + 2)) - 2, (pos + ((temp + 1) *
                    (MenuHeight + 4))) - 3);
            }
        }
        (*(int *)&MenuImageSeg[menu * 34]) = 1;
        setcolor(PenColor);
        ShowMouse();
        LimitMouse((*(int *)&DropLeft[menu * 34]) + 3, 0, (*(int
            *)&DropRight[menu * 34]) - 3, (*(int *)&DropBottom[menu * 34]) -
            3);
    }
    return 1;
}
