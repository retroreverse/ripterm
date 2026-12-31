/* Consume F1 without disturbing other keystrokes. */

extern int far bioskey();

int far HelpKey(void)
{
    int scan;

    scan = ((unsigned)((bioskey(1)) & (-256))) >> 8;
    if (scan == 59) {
        bioskey(0);
        return 1;
    } else {
        return 0;
    }
}
