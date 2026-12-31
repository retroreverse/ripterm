/* BIOS keyboard and break handling. */

int KeysReady = 0;  /* Used by InitKeys and KeyFlags */
int KeyTestFn = 1;  /* Shared by InitKeys and KeyReady */
int KeyFlagsFn = 2;  /* Shared by InitKeys and PeekKey */
int ReadKeyFn = 0;  /* Used by InitKeys and KeyFlags */
int BreakCheck = -1;  /* Used by CheckBreak and ResetKeys */
int ExtendedKeys = 1;  /* Shared by BasicKeys and InitKeys */
int BreakHook = 0;  /* Shared by ResetKeys and SetBreak */
int OldBreak = -1;  /* Shared by RestoreBreak and SetBreak */
int SetBreakValue = 0;  /* Referenced by SetBreak */
int BreakCount = 0;  /* Referenced by SetBreak */
