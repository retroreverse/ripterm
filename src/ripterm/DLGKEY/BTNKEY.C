/* Count the buttons with a scan code or an edit field. */

typedef struct {
    char face[36];  /* Face */
    unsigned char scan;  /* Scan code */
    int enter, edit;  /* Enter, Edit */
    char options[15];  /* Options */
} KeyButton;

/* Count the buttons with a scan code or an edit field. Called by DoDialog. */
int far ButtonKey(int count, KeyButton *volatile buttons)
{
    int keys, i;  /* Value returned to the caller */

    keys = 0;
    for (i = 0; i < count; i++)
        if (buttons[i].scan || buttons[i].edit)
            keys++;
    return keys;
}
