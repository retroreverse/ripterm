/* Split field. */

extern char VarFlag5[];  /* Variable flag 5 shared across routines */
extern long far strchr();

/* Split field. Calls strchr. */
void far SplitField(char far *text, char far *name, char far *value)
{
    char far *ptr;  /* Result from strchr */

    (*(long far *)value) = VarFlag5;
    (*(long far *)name) = VarFlag5;
    if ((*(char far *)text) == 63) {
        if ((ptr = (char far *)strchr(text + 1, 63))) {
            (*(char far *)ptr) = 0;
            (*(int *)(char *)&ptr)++;
            (*(long far *)value) = (*(long *)&ptr);
        }
        (*(long far *)name) = (long)(text + 1);
        return;
    }
    (*(long far *)value) = (*(long *)&text);
}
