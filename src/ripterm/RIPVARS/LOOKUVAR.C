/* Lookup var. */

extern long VariableList;  /* Shared by LookupVar and ListVariables */
extern int far stricmp();

/* Determine the lookup variable. Calls stricmp. */
long far LookupVar(long name)
{
    char far *node;  /* Value returned to the caller */
    char far *entry;  /* Entry */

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
