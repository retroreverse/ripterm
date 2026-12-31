/* Param size. */

extern long TextFace;
extern char far *RiptablePtr;

long far ParamTable() { }

int far ParamSize(void)
{
    RiptablePtr = (char far *)ParamTable(TextFace);
    return ((*(unsigned char far *)(RiptablePtr + 2)) - (*(unsigned char far
        *)RiptablePtr)) + 1;
}
