/* Valid name. */

extern char _ctype[];  /* Ctype shared across routines */
extern unsigned far strlen();

/* Determine the valid name. Calls strlen. */
int far ValidName(char far *name)
{
    int value, j;  /* Result from strlen */

    if ((value = strlen(name)) > 19) {
        return 0;
    }
    j = 0;
    while (j < value) {
        if ((!j && !((*(signed char *)&(_ctype + 1)[(*(signed char far
            *)(name + j))]) & 12)) || (!((*(signed char *)&(_ctype +
            1)[(*(signed char far *)(name + j))]) & 14) && (*(char far
            *)(name + j)) != 95)) {
            return 0;
        }
        j++;
    }
    return 1;
}
