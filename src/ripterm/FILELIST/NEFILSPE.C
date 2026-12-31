/* Next file spec. */

extern char _ctype[];  /* Ctype shared across routines */
extern int far strcpy();
extern long far strrchr();

/* Handle next file spec. Calls strrchr and strcpy. */
void far NextFileSpec(char far *text)
{
    int value;
    char far *ptr;  /* Result from strrchr */
    char far *ptr2;  /* Pointer 2 */

    ptr2 = text + 434;
    for (;;) {
        value = (*(signed char far *)(*(char far * far *)(text + 430)));
        if (!((*(signed char *)&(_ctype + 1)[value]) & 1) && value != 44 &&
            value != 59) {
            goto resume;
        }
        (*(int far *)(text + 430))++;
    }
    do {
        (*(char far *)ptr2) = (char)value;
        (*(int *)(char *)&ptr2)++;
        (*(int far *)(text + 430))++;
        value = (*(signed char far *)(*(char far * far *)(text + 430)));
    resume:;
    } while (!((*(signed char *)&(_ctype + 1)[value]) & 1) && value != 44 &&
        value != 59 && value);
    (*(char far *)ptr2) = 0;
    ptr = (char far *)strrchr(text + 434, 92);
    if (!ptr) {
        ptr = (char far *)strrchr(text + 434, 58);
    }
    if (ptr) {
        (*(int *)(char *)&ptr)++;
    } else {
        ptr = text + 434;
    }
    strcpy(text + 562, ptr);
    (*(char far *)ptr) = 0;
}
