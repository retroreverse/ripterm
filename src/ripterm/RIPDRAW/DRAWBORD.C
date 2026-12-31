/* Draw border. */

int cdecl __abs__(int);
extern int far SortCorners();
extern int far BoxCorners();

/* Draw border. Calls SortCorners and BoxCorners. */
void far DrawBorder(int x, int y, int corner, int width, long height)
{
    int value, pos, count;  /* Current position, Element count */

    value = (__abs__(width - y)) + 1;
    SortCorners((char far *)&x, (char far *)&y, (char far *)&corner, (char
        far *)&width);
    if (value < 12) {
        pos = 1;
        count = 1;
    } else {
        if (value < 25) {
            pos = 3;
            count = 2;
        } else {
            if (value < 40) {
                pos = 4;
                count = 3;
            } else {
                if (value < 75) {
                    pos = 6;
                } else {
                    if (value >= 150) {
                        goto check;
                    }
                    pos = 7;
                }
                count = 5;
                goto doBoxCorners;
            check:;
                if (value < 200) {
                    pos = 8;
                    count = 6;
                } else {
                    if (value < 250) {
                        pos = 10;
                        count = 7;
                    } else {
                        if (value < 300) {
                            pos = 11;
                            count = 8;
                        } else {
                            pos = 13;
                            count = 9;
                        }
                    }
                }
            }
        }
    }
doBoxCorners:;
    BoxCorners(x + pos, y + count, corner - pos, width - count, height);
}
