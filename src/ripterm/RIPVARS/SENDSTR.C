/* Send string. */

extern char AddCrLf;  /* Add cr lf shared across routines */
extern int far TermChar(char);

/* Send string. Calls TermChar. */
void far SendString(char far *text)
{
    for (; text && (*(char far *)text) != 0; (*(int *)(char *)&text)++) {
        if ((*(char far *)text) != 10 || !AddCrLf) {
            TermChar((*(char far *)text));
        }
    }
}
