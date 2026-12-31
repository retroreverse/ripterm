/* Read var. */

extern int far GetVariable();

/* Local call target for BCC. The object joiner resolves LookupVar in its own module. */
long far LookupVar() { }

/* Read variable. Calls LookupVar and GetVariable. */
long far ReadVar(long src)
{
    char far *value;  /* Result from LookupVar */

    if ((value = (char far *)LookupVar(src))) {
        return (*(long far *)((*(char far * far *)(value + 8)) + 4));
    }
    GetVariable(src);
}
