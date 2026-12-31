/* Find the previous edit field, wrapping at the end. */

#include "RIPTYPES.H"

/* Find the previous edit field, wrapping at the end. Called by DoDialog. */
int far PrevButton(int count, int current, DialogButton far *buttons)
{
    int i;

    for (i = current - 1; i >= 0; i--) {
        if (buttons[i].text && buttons[i].field.limit > 0) {
            if (i == current)
                return -1;
            else
                return i;
        }
    }
    if (count - 1 != current) {
        for (i = count - 1; i >= 0; i--) {
            if (buttons[i].text && buttons[i].field.limit > 0) {
                if (i == current)
                    return -1;
                else
                    return i;
            }
        }
    }
    return -1;
}
