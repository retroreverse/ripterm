/* Alloc fields. */

extern char FieldList[];
extern long far GetMemory();

int far FreeFields() { }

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
