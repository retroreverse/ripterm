/* Lookup var. */

extern long VariableList;
extern int far stricmp();

long far LookupVar(long name)
{
    char far *node;
    char far *entry;

    if (VariableList) {
        node = (*(char far * *)&VariableList);
        while (node) {
            entry = (*(char far * far *)(node + 8));
            if (entry && (*(long far *)entry) && !(stricmp(name, (*(long far
                *)entry)))) {
                return node;
            }
            node = (*(char far * far *)node);
        }
    }
    return 0L;
}
