/* Read a key through the selected BIOS service. */

extern int KeysReady;  /* Keys ready shared across routines */
extern char ReadKeyFn;  /* Read key function shared across routines */
extern int far int86();

/* Local call target for BCC. The object joiner resolves InitKeys in its own module. */
int far InitKeys() { }
/* Local call target for BCC. The object joiner resolves CheckBreak in its own module. */
int far CheckBreak() { }

/* Read a keystroke, preserving the extended key sequence. */
int far ReadKey(void)
{
    char regs[16];  /* Regs */

    if (!KeysReady) {
        InitKeys();
    }
    (*(char *)(regs + 1)) = ReadKeyFn;
    int86(22, regs, regs);
    if (!(*(int *)regs)) {
        return 0;
    }
    if ((*(unsigned char *)regs) == 224) {
        (*(char *)regs) = 0;
    }
    if ((*(char *)regs) != 0) {
        (*(char *)(regs + 1)) = 0;
    }
    CheckBreak();
    return (*(int *)regs);
}
