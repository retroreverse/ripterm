/* Count lines. */

extern char MenuTitles[];
extern char MenuCount[];
extern char MenuItems[];
extern char MenuWidth[];
extern char MenuLeft[];
extern char MenuTop[];
extern char MenuRight[];
extern char MenuBottom[];
extern char MenuImage[];
extern char MenuImageSeg[];
extern char DropLeft[];
extern char DropTop[];
extern char DropRight[];
extern char DropBottom[];
extern char MenuValue[];
extern int MenuCharWidth;
extern int MenuHeight;
extern int far strlen();
extern int far CountChar(char far *, char);

void far CountLines(void)
{
    int i, j, count;
    int temp;
    int length;

    temp = 0;
    i = 0;
    do {
        (*(int *)&MenuImageSeg[i * 34]) = 0;
        (*(int *)&MenuValue[i * 34]) = 0;
        (*(int *)&MenuLeft[i * 34]) = temp;
        (*(int *)&MenuTop[i * 34]) = 0;
        (*(int *)&MenuRight[i * 34]) = (temp + ((length = strlen((*(long
            *)&MenuTitles[i * 34]))) * MenuCharWidth)) - 1;
        (*(int *)&MenuBottom[i * 34]) = MenuHeight + 7;
        (*(int *)&DropLeft[i * 34]) = (*(int *)&MenuLeft[i * 34]);
        (*(int *)&DropTop[i * 34]) = MenuHeight + 8;
        temp = (*(int *)&MenuRight[i * 34]) + 1;
        if ((*(int *)&MenuCount[i * 34]) && (*(long *)&MenuItems[i * 34])) {
            (*(int *)&MenuImage[i * 34]) = 0;
            j = 0;
            for (; (*(int *)&MenuCount[i * 34]) > j; j++) {
                count = (strlen((*(long far *)((*(char far * *)&MenuItems[i *
                    34]) + (j * 12))))) - (CountChar((char far *)(*(long far
                    *)((*(char far * *)&MenuItems[i * 34]) + (j * 12))),
                    (char)126));
                if ((*(int *)&MenuImage[i * 34]) < count) {
                    (*(int *)&MenuImage[i * 34]) = count;
                }
            }
            if ((*(int *)&MenuWidth[i * 34])) {
                (*(int *)&MenuImage[i * 34]) += 2;
            }
            if ((*(int *)&MenuImage[i * 34]) < length) {
                (*(int *)&MenuImage[i * 34]) = length;
            }
        }
        (*(int *)&DropRight[i * 34]) = ((*(int *)&DropLeft[i * 34]) + ((*(int
            *)&MenuImage[i * 34]) * MenuCharWidth)) + 15;
        (*(int *)&DropBottom[i * 34]) = ((*(int *)&DropTop[i * 34]) + ((*(int
            *)&MenuCount[i * 34]) * (MenuHeight + 4))) + 8;
        i++;
    } while (i < 7);
}
