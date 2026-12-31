/* Parse prompt. */

extern char _ctype[];  /* Ctype shared across routines */
extern int far atol();
extern long far strchr();
extern int far strcpy();
extern int far strupr();

/* Local call target for BCC. The object joiner resolves ValidName in its own module. */
int far ValidName() { }
/* Local call target for BCC. The object joiner resolves AskValue in its own module. */
int far AskValue() { }

/* Parse prompt. Calls ValidName and AskValue. */
int far ParsePrompt(long prompt, long result)
{
    int i;
    char far *ptr;  /* Result from strchr */
    char far *ptr2;  /* Result from strchr */
    char buf[20];  /* Passed to strcpy */

    i = 0;
    if ((ptr = (char far *)strchr(result, 58))) {
        (*(char far *)ptr) = 0;
        if ((ptr2 = (char far *)strchr(result, 44))) {
            (*(char far *)ptr2) = 0;
            if (!((*(signed char *)&(_ctype + 1)[(*(signed char far *)(ptr2 +
                1))]) & 2)) {
                return 0;
            }
            i = atol(ptr2 + 1);
        }
        if (!(ValidName(result))) {
            (*(char far *)ptr) = 58;
            if (ptr2) {
                (*(char far *)ptr2) = 44;
            }
            return 0;
        }
        strcpy(buf, result);
        strupr(result);
        (*(char far *)ptr) = 58;
        (*(int *)(char *)&ptr)++;
        if (ptr2) {
            (*(char far *)ptr2) = 44;
        }
        return AskValue(prompt, buf, i, ptr);
    }
    if ((ptr2 = (char far *)strchr(result, 44))) {
        (*(char far *)ptr2) = 0;
        if (!((*(signed char *)&(_ctype + 1)[(*(signed char far *)(ptr2 +
            1))]) & 2)) {
            return 0;
        }
        i = atol(ptr2 + 1);
    }
    if (ValidName(result)) {
        strcpy(buf, result);
        strupr(result);
        if (ptr2) {
            (*(char far *)ptr2) = 44;
        }
        return AskValue(prompt, buf, i, 0L);
    }
    if (ptr2) {
        (*(char far *)ptr2) = 44;
    }
    return 0;
}
