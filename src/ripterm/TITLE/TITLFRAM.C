/* Title frame. */

extern int far TitleRect();

/* Determine the title frame. Calls TitleRect. */
int far TitleFrame(int window, int flags, long title, int mode)
{
    int temp;
    int temp2;
    int temp3;
    int temp4;

    TitleRect(title, mode, 0, (char far *)&temp, (char far *)&temp2, (char
        far *)&temp3, (char far *)&temp4);
    if (window >= temp && window <= temp3 && flags >= temp2 && flags <=
        temp4) {
        return 1;
    }
    return 0;
}
