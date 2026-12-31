/* Edit key. */

extern long InsertMode;  /* Insert mode shared across routines */
extern int EditlineValue2;  /* Shared by EditKey and EditLine */
extern int EditCode;  /* Shared by EditKey and EditLine */
extern int far bioskey();

/* Edit key. Calls bioskey. */
int far EditKey(void)
{
    int result;  /* Result from bioskey */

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
