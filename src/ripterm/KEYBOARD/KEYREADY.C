/* Key ready. */

extern int KeysReady;  /* Keys ready shared across routines */
extern int KeyTestFn;  /* Shared by InitKeys and KeyReady */
extern int far BiosKeyReady();

/* Local call target for BCC. The object joiner resolves InitKeys in its own module. */
int far InitKeys() { }
/* Local call target for BCC. The object joiner resolves CheckBreak in its own module. */
int far CheckBreak() { }

/* Check for pending keyboard input. */
int far KeyReady(void)
{
    int regs;  /* Result from BiosKeyReady */

    if (!KeysReady) {
        InitKeys();
    }
    regs = BiosKeyReady(KeyTestFn);
    if (KeyTestFn == 1) {
        CheckBreak();
    }
    return regs;
}
