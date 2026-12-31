/* Param size. */

extern long TextFace;  /* Text face shared across routines */
extern char far *RiptablePtr;  /* Shared by DrawButton and ParamSize */

/* Local call target for BCC. The object joiner resolves ParamTable in its own module. */
long far ParamTable() { }

/* Determine the parameter size. Calls ParamTable. */
int far ParamSize(void)
{
    RiptablePtr = (char far *)ParamTable(TextFace);
    return ((*(unsigned char far *)(RiptablePtr + 2)) - (*(unsigned char far
        *)RiptablePtr)) + 1;
}
