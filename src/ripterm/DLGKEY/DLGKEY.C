/* Dialog key. */

extern int far bioskey();

int far DialogKey(int value, char far *dest)
{
    int value2, j;

    if (((value2 = bioskey(1)) & 255) != 27) {
        value2 >>= 8;
        if (value2) {
            j = 0;
            while (j < value) {
                if ((*(int far *)(dest + (j * 56) + 39))) {
                    return 1;
                }
                if ((value2 == 28 && (*(int far *)(dest + (j * 56) + 37))) ||
                    (*(unsigned char far *)(dest + (j * 56) + 36)) == value2) {
                    return 1;
                }
                j++;
            }
        }
    }
    return 0;
}
