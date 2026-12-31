/* Count selected buttons in a group. */

#pragma option -a-

typedef struct {
    int left, top, right, bottom;
    int flags;
    char style[6];
    int group;
    char text[37];
    int selected;
    char action[15];
} Button;

extern Button *Buttons;
extern unsigned char ButtonCount;

int ButtonAt(int group)
{
    int count = 0;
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
