/* Free macro rows. */

extern char MacroBuf[];
extern char MacroBuf2[];
extern char MacroBuf3[];
extern char MacroBuf4[];
extern char MacroBuf5[];
extern int far FreeBlock();

void far FreeMacroRows(void)
{
    FreeBlock(MacroBuf);
    FreeBlock(MacroBuf2);
    FreeBlock(MacroBuf3);
    FreeBlock(MacroBuf4);
    FreeBlock(MacroBuf5);
}
