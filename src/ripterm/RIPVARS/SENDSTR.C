/* Send string. */

extern char AddCrLf;
extern int far TermChar(char);

void far SendString(char far *text)
{
    for (; text && (*(char far *)text) != 0; (*(int *)(char *)&text)++) {
        if ((*(char far *)text) != 10 || !AddCrLf) {
            TermChar((*(char far *)text));
        }
    }
}
