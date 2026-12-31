/* Key flags. */

extern int KeysReady;  /* Keys ready shared across routines */
extern char ReadKeyFn;  /* Read key function shared across routines */
extern int far int86();

/* Local call target for BCC. The object joiner resolves InitKeys in its own module. */
int far InitKeys() { }
/* Local call target for BCC. The object joiner resolves CheckBreak in its own module. */
int far CheckBreak() { }

/* Determine the key flags. Calls InitKeys and CheckBreak. */
int far KeyFlags(void)
{
    char regs[16];  /* Regs */

    if (!KeysReady) {
        InitKeys();
    }
    (*(char *)(regs + 1)) = ReadKeyFn;
    int86(22, regs, regs);
    CheckBreak();
    return (*(int *)regs);
}
