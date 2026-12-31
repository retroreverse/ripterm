/* Find the next edit field, wrapping at the end. */

#include "RIPTYPES.H"

/* Find the next edit field, wrapping at the end. Called by DoDialog. */
int far NextButton(int count, int current, DialogButton far *buttons)
{
    int i;

    for (i = current + 1; i < count; i++) {
        if (buttons[i].text && buttons[i].field.limit > 0) {
            if (i == current)
                return -1;
            else
                return i;
        }
    }
    if (current > 0) {
        for (i = 0; i < current; i++) {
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
