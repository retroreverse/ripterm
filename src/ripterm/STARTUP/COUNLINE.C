/* Count lines. */

extern char MenuTitles[];  /* Menu titles shared across routines */
extern char MenuCount[];  /* Menu count shared across routines */
extern char MenuItems[];  /* Menu items shared across routines */
extern char MenuWidth[];  /* Shared by PullDown and CountLines */
extern char MenuLeft[];  /* Menu left shared across routines */
extern char MenuTop[];  /* Shared by MenuAt and CountLines */
extern char MenuRight[];  /* Menu right shared across routines */
extern char MenuBottom[];  /* Shared by MenuAt and CountLines */
extern char MenuImage[];  /* Shared by PullDown and CountLines */
extern char MenuImageSeg[];  /* Menu image seg shared across routines */
extern char DropLeft[];  /* Drop left shared across routines */
extern char DropTop[];  /* Drop top shared across routines */
extern char DropRight[];  /* Drop right shared across routines */
extern char DropBottom[];  /* Drop bottom shared across routines */
extern char MenuValue[];  /* Shared by PullDown and CountLines */
extern int MenuCharWidth;  /* Menu character width shared across routines */
extern int MenuHeight;  /* Menu height shared across routines */
extern int far strlen();
extern int far CountChar(char far *, char);

/* Count lines. Calls CountChar. */
void far CountLines(void)
{
    int i, j, count;  /* Element count */
    int temp;
    int length;  /* Result from strlen */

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
