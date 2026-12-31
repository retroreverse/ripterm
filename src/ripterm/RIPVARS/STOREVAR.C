/* Store var. */

extern int far PutVariable();

int far SetVar() { }

int far StoreVar(long name, long value)
{
    if (PutVariable(name, value)) {
        return 1;
    }
    return SetVar(name, value);
}
