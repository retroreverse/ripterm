/* Keep the new value in the session variable list. */

extern char VarList[];  /* Referenced by SetVar */
extern int far farfree();
extern int far strcpy();
extern int far strlen();
extern long far GetMemory();
extern long far ListAdd();

/* Local call target for BCC. The object joiner resolves LookupVar in its own module. */
long far LookupVar() { }

/* Keep the new value in the session variable list. Uses GetMemory and ListAdd. */
int far SetVar(long name, long value)
{
    char far *entry;  /* Result from LookupVar */
    char far *key;  /* Result from GetMemory */
    char far *copy;  /* Copy */

    if (!name || !value) {
        return 0;
    }
    if (!(key = (char far *)GetMemory(8))) {
        return 0;
    }
    if (!((*(long far *)key) = GetMemory((strlen(name)) + 1))) {
    dofarfree:;
        farfree(key);
        return 0;
    }
    if (!((*(long far *)(key + 4)) = GetMemory((strlen(value)) + 1))) {
    dofarfree2:;
        farfree((*(long far *)key));
        goto dofarfree;
    }
    strcpy((*(long far *)key), name);
    strcpy((*(long far *)(key + 4)), value);
    if ((entry = (char far *)LookupVar(name))) {
        copy = (*(char far * far *)(entry + 8));
        if ((*(long far *)copy)) {
            farfree((*(long far *)copy));
        }
        if ((*(long far *)(copy + 4))) {
            farfree((*(long far *)(copy + 4)));
        }
        (*(long far *)copy) = (*(long far *)key);
        (*(long far *)(copy + 4)) = (*(long far *)(key + 4));
        farfree(key);
    } else {
        if (!(ListAdd(VarList, key))) {
            farfree((*(long far *)(key + 4)));
            goto dofarfree2;
        }
    }
    return 1;
}
