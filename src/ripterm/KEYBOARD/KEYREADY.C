/* Key ready. */

extern int KeysReady;
extern int KeyTestFn;
extern int far BiosKeyReady();

int far InitKeys() { }
int far CheckBreak() { }

int far KeyReady(void)
{
    int regs;

    if (!KeysReady) {
        InitKeys();
    }
    regs = BiosKeyReady(KeyTestFn);
    if (KeyTestFn == 1) {
        CheckBreak();
    }
    return regs;
}
