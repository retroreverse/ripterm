/* Alloc macro rows. */

extern long MacroBuf;  /* Working buffer used by AllocMacroRows */
extern long MacroBuf2;  /* Working buffer used by AllocMacroRows */
extern long MacroBuf3;  /* Working buffer used by AllocMacroRows */
extern long MacroBuf4;  /* Working buffer used by AllocMacroRows */
extern long MacroBuf5;  /* Working buffer used by AllocMacroRows */
extern long AllocMacroRowsBuf;  /* Working buffer used by AllocMacroRows */
extern long AllocMacroRowsCtrl;  /* Referenced by AllocMacroRows */
extern long AllocMacroRowsCtrl2;  /* Referenced by AllocMacroRows */
extern long AllocMacroRowsCtrl3;  /* Referenced by AllocMacroRows */
extern long AllocMacroRowsBuf2;  /* Working buffer used by AllocMacroRows */
extern long far GetMemory();

/* Local call target for BCC. The object joiner resolves FreeMacroRows in its own module. */
int far FreeMacroRows() { }

/* Allocate macro rows. Calls GetMemory and FreeMacroRows. */
int far AllocMacroRows(void)
{
    AllocMacroRowsBuf = (MacroBuf = GetMemory(45));
    AllocMacroRowsCtrl = (MacroBuf2 = GetMemory(45));
    AllocMacroRowsCtrl2 = (MacroBuf3 = GetMemory(45));
    AllocMacroRowsCtrl3 = (MacroBuf4 = GetMemory(45));
    AllocMacroRowsBuf2 = (MacroBuf5 = GetMemory(45));
    if (!MacroBuf || !MacroBuf2 || !MacroBuf3 || !MacroBuf4 || !MacroBuf5) {
        FreeMacroRows();
        return 0;
    }
    return 1;
}
