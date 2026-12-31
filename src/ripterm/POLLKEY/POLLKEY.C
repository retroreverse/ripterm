/* Dialog key input. */

extern char _ctype[];
extern char ScanCode[];
extern int AsciiCode;
extern int far bioskey();
extern int far toupper();

int far PollKey(void)
{
    int value;
    int scan;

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
