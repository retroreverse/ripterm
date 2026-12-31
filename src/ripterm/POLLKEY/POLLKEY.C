/* Dialog key input. */

extern char _ctype[];  /* Ctype shared across routines */
extern char ScanCode[];  /* Shared by PickHelp and PollKey */
extern int AsciiCode;  /* Shared by EscapeKey and PollKey */
extern int far bioskey();
extern int far toupper();

/* Poll key. Calls bioskey and toupper. */
int far PollKey(void)
{
    int value;  /* Result from bioskey */
    int scan;  /* Scan code */

    if (!(bioskey(1))) {
        (*(long *)ScanCode) = -1L;
        return 0;
    }
    value = bioskey(0);
    scan = ((unsigned)(value & (-256))) >> 8;
    value = value & 255;
    AsciiCode = value;
    (*(int *)ScanCode) = scan;
    if ((((_ctype + 1)[AsciiCode]) & 12) != 0) {
        AsciiCode = toupper(AsciiCode);
    }
    if (AsciiCode == 27) return 1;
    else return 0;
}
