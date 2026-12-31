/* Count selected buttons in a group. */

#pragma option -a-

typedef struct {
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
    int flags;  /* Option bits */
    char style[6];  /* Style */
    int group;  /* Group */
    char text[37];  /* Text buffer */
    int selected;  /* Selected */
    char action[15];  /* Action code */
} Button;

extern Button *Buttons;  /* Buttons shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */

/* Count selected buttons in a group. Called by Terminal. */
int ButtonAt(int group)
{
    int count = 0;  /* Value returned to the caller */
    int i;

    if (group > 36)
        return 0;
    for (i = 0; i < ButtonCount; i++) {
        if (group == -1) {
            if ((Buttons[i].flags & 0x4000) && Buttons[i].selected)
                count++;
        } else if (Buttons[i].group == group &&
                   (Buttons[i].flags & 0x4000) && Buttons[i].selected)
            count++;
    }
    return count;
}
