/* Check the string for special button characters. */

extern char ButtonData[];  /* Shared by DrawButton and ScanParam */

/* Check the string for special button characters. Called by DrawButton. */
int far ScanParam(char far *text)
{
    while ((*(char far *)text) != 0) {
        if ((ButtonData[(*(signed char far *)text)]) != 0) {
            return 1;
        }
        (*(int *)(char *)&text)++;
    }
    return 0;
}
