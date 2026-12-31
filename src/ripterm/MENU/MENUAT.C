/* Menu at. */

extern char MenuLeft[];
extern char MenuTop[];
extern char MenuRight[];
extern char MenuBottom[];

int far MenuAt(int x, int y)
{
    int i;

    i = 0;
    do {
        if ((*(int *)&MenuLeft[i * 34]) <= x && (*(int *)&MenuRight[i * 34])
            >= x && (*(int *)&MenuTop[i * 34]) <= y && (*(int *)&MenuBottom[i
            * 34]) >= y) {
            return i;
        }
        i++;
    } while (i < 7);
    return -1;
}
