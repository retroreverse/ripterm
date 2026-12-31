/* Init keys. */

extern int KeysReady;  /* Keys ready shared across routines */
extern int KeyTestFn;  /* Shared by InitKeys and KeyReady */
extern int KeyFlagsFn;  /* Shared by InitKeys and PeekKey */
extern int ReadKeyFn;  /* Read key function shared across routines */
extern int ExtendedKeys;  /* Shared by BasicKeys and InitKeys */

/* Local call target for BCC. The object joiner resolves EnhancedKeys in its own module. */
int far EnhancedKeys() { }

/* Initialize keys. Calls EnhancedKeys. */
void far InitKeys(void)
{
    KeysReady = 1;
    if (ExtendedKeys && EnhancedKeys()) {
        KeyTestFn |= 16;
        KeyFlagsFn |= 16;
        ReadKeyFn |= 16;
    }
}
