/* Find the first live button for this key or Enter. */

extern char far *Buttons;
extern unsigned char ButtonCount;
extern int far toupper();

int far FindHotKey(int key)
{
    int button;

    if (key >= 0) {
        key = toupper(key);
        button = 0;
        while (ButtonCount > button) {
            if ((*(unsigned char far *)(Buttons + (button * 72) + 15)) == 255
                || (key == 13 && (*(char far *)(Buttons + (button * 72) +
                63)) != 0) || ((*(char far *)(Buttons + (button * 72) + 14))
                != 0 && (*(unsigned char far *)(Buttons + (button * 72) +
                15)) == key)) {
                return button;
            }
            button++;
        }
    }
    return -1;
}
