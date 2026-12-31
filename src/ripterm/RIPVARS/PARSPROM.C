/* Parse prompt. */

extern char _ctype[];
extern int far atol();
extern long far strchr();
extern int far strcpy();
extern int far strupr();

int far ValidName() { }
int far AskValue() { }

int far ParsePrompt(long prompt, long result)
{
    int i;
    char far *ptr;
    char far *ptr2;
    char buf[20];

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
