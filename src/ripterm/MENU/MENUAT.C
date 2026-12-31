/* Menu at. */

extern char MenuLeft[];  /* Menu left shared across routines */
extern char MenuTop[];  /* Shared by MenuAt and CountLines */
extern char MenuRight[];  /* Menu right shared across routines */
extern char MenuBottom[];  /* Shared by MenuAt and CountLines */

/* Determine the menu at. Called by MouseMenu. */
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
