/* Read var. */

extern int far GetVariable();

long far LookupVar() { }

long far ReadVar(long src)
{
    char far *value;

    if ((value = (char far *)LookupVar(src))) {
        return (*(long far *)((*(char far * far *)(value + 8)) + 4));
    }
    GetVariable(src);
}
