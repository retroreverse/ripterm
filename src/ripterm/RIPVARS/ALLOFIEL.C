/* Alloc fields. */

extern char FieldList[];  /* Field list shared across routines */
extern long far GetMemory();

/* Local call target for BCC. The object joiner resolves FreeFields in its own module. */
int far FreeFields() { }

/* Process field events for the allocate dialog. Calls GetMemory and FreeFields. */
int far AllocFields(void)
{
    int i;

    i = 0;
    do {
        if (!((*(long *)&FieldList[i << 2]) = GetMemory(61))) {
            FreeFields();
            return 0;
        }
        i++;
    } while (i < 20);
    return 1;
}
