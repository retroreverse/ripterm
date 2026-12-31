/* Clean path. */

extern char _ctype[];  /* Ctype shared across routines */
extern int far strupr();
extern int far TrimRight();
extern int far TrimLeft();

/* Local call target for BCC. The object joiner resolves JoinPath in its own module. */
int far JoinPath() { }

/* Clean path. Uses JoinPath and TrimLeft. */
void far CleanPath(char far *dest, char far *path, long file)
{
    char far *ptr;

    (*(char far *)path) = 0;
    goto check;
    do {
        (*(int *)(char *)&dest)++;
    resume:;
    } while ((*(char far *)dest) != 0 && (((_ctype + 1)[(*(signed char far
        *)dest)]) & 1) != 0);
    if (!!(*(signed char far *)dest)) {
        ptr = dest;
        while ((*(char far *)ptr) != 0 && !((*(signed char *)&(_ctype +
            1)[(*(signed char far *)ptr)]) & 1)) {
            (*(int *)(char *)&ptr)++;
        }
        if ((*(char far *)ptr) != 0) {
            (*(char far *)ptr) = 0;
            JoinPath(dest, file, path);
            (*(char far *)ptr) = 32;
            dest = ptr;
        } else {
            JoinPath(dest, file, path);
            goto doTrimRight;
        }
    check:;
        if ((*(char far *)dest) != 0) {
            goto resume;
        }
    doTrimRight:;
        TrimRight(path);
        TrimLeft(path);
        strupr(path);
    }
}
