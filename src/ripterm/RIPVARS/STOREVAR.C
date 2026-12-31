/* Store var. */

extern int far PutVariable();

/* Local call target for BCC. The object joiner resolves SetVar in its own module. */
int far SetVar() { }

/* Store variable. Calls PutVariable and SetVar. */
int far StoreVar(long name, long value)
{
    if (PutVariable(name, value)) {
        return 1;
    }
    return SetVar(name, value);
}
