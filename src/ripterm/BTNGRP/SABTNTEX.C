/* Save button text. */

extern char ButtonText[];
extern int far farfree();
extern int far strcpy();
extern int far strlen();
extern long far GetMemory();

int far SaveButtonText(long text, int slot)
{
    long length;

    if (!(length = GetMemory((strlen(text)) + 1))) {
        return 0;
    }
    if ((*(long *)&ButtonText[slot << 2])) {
        farfree((*(long *)&ButtonText[slot << 2]));
    }
    (*(long *)&ButtonText[slot << 2]) = length;
    strcpy(length, text);
    return 1;
}
