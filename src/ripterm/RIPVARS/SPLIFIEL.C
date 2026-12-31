/* Split field. */

extern char VarFlag5[];
extern long far strchr();

void far SplitField(char far *text, char far *name, char far *value)
{
    char far *ptr;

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
