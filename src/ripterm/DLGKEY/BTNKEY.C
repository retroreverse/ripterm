/* Count the buttons with a scan code or an edit field. */

typedef struct {
    char face[36];
    unsigned char scan;
    int enter, edit;
    char options[15];
} KeyButton;

int far ButtonKey(int count, KeyButton *volatile buttons)
{
    int keys, i;

    keys = 0;
    for (i = 0; i < count; i++)
        if (buttons[i].scan || buttons[i].edit)
            keys++;
    return keys;
}
