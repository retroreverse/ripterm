/* Escape key test. */

extern char _ctype[];  /* Ctype shared across routines */
extern int AsciiCode;  /* Shared by EscapeKey and PollKey */
extern int far bioskey();
extern int far toupper();

/* Determine the escape key. Calls bioskey and toupper. */
int far EscapeKey(void)
{
    int key;  /* Result from bioskey */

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
