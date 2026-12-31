/* Escape key test. */

extern char _ctype[];
extern int AsciiCode;
extern int far bioskey();
extern int far toupper();

int far EscapeKey(void)
{
    int key;

    if (!(key = bioskey(1))) {
        AsciiCode = -1;
        return 0;
    }
    AsciiCode = key & 255;
    if ((((_ctype + 1)[AsciiCode]) & 12) != 0) {
        AsciiCode = toupper(AsciiCode);
    }
    if (AsciiCode == 27) {
        bioskey(0);
        return 1;
    } else return 0;
}
