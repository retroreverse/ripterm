/* Default button. */

extern int far bioskey();

/* Determine the default button. Calls bioskey. */
int far DefaultButton(int count, char far *buttons)
{
    int i;

    if (((bioskey(1)) >> 8) == 28) {
        i = 0;
        while (i < count) {
            if ((*(int far *)(buttons + (i * 56) + 37))) {
                return 1;
            }
            i++;
        }
    }
    return 0;
}
