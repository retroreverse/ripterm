/* Choice at. */

extern int far GetMouse();

/* Determine the choice at. Calls GetMouse. */
int far ChoiceAt(int value, char far *dest)
{
    int i;
    int temp;
    int temp2;

    GetMouse((char far *)&temp, (char far *)&temp2);
    i = 0;
    while (i < value) {
        if ((*(int far *)(dest + (i << 3))) <= temp && (*(int far *)(dest +
            (i << 3) + 4)) >= temp && (*(int far *)(dest + (i << 3) + 2)) <=
            temp2 && (*(int far *)(dest + (i << 3) + 6)) >= temp2) {
            return i;
        }
        i++;
    }
    return 0;
}
