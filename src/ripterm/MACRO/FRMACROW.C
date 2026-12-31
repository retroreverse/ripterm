/* Free macro rows. */

extern char MacroBuf[];  /* Working buffer used by AllocMacroRows */
extern char MacroBuf2[];  /* Working buffer used by AllocMacroRows */
extern char MacroBuf3[];  /* Working buffer used by AllocMacroRows */
extern char MacroBuf4[];  /* Working buffer used by AllocMacroRows */
extern char MacroBuf5[];  /* Working buffer used by AllocMacroRows */
extern int far FreeBlock();

/* Free macro rows. Calls FreeBlock. */
void far FreeMacroRows(void)
{
    FreeBlock(MacroBuf);
    FreeBlock(MacroBuf2);
    FreeBlock(MacroBuf3);
    FreeBlock(MacroBuf4);
    FreeBlock(MacroBuf5);
}
