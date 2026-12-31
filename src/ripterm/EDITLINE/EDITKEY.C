/* Edit key. */

extern long InsertMode;
extern int EditlineValue2;
extern int EditCode;
extern int far bioskey();

int far EditKey(void)
{
    int result;

    EditlineValue2 = 0;
    do {
    } while (!(bioskey(1)));
    EditCode = bioskey(2);
    if (!InsertMode && EditCode & 8) {
        EditlineValue2 = 1;
        result = 7181;
    } else {
        result = bioskey(0);
    }
    return result;
}
