/* Alloc macro rows. */

extern long MacroBuf;
extern long MacroBuf2;
extern long MacroBuf3;
extern long MacroBuf4;
extern long MacroBuf5;
extern long AllocMacroRowsBuf;
extern long AllocMacroRowsCtrl;
extern long AllocMacroRowsCtrl2;
extern long AllocMacroRowsCtrl3;
extern long AllocMacroRowsBuf2;
extern long far GetMemory();

int far FreeMacroRows() { }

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
