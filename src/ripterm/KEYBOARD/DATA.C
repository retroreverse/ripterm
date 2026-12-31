/* BIOS keyboard and break handling. */

int KeysReady = 0;
int KeyTestFn = 1;
int KeyFlagsFn = 2;
int ReadKeyFn = 0;
int BreakCheck = -1;
int ExtendedKeys = 1;
int BreakHook = 0;
int OldBreak = -1;
int SetBreakValue = 0;
int BreakCount = 0;
