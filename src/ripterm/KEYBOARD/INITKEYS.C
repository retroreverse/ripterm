/* Init keys. */

extern int KeysReady;
extern int KeyTestFn;
extern int KeyFlagsFn;
extern int ReadKeyFn;
extern int ExtendedKeys;

int far EnhancedKeys() { }

void far InitKeys(void)
{
    KeysReady = 1;
    if (ExtendedKeys && EnhancedKeys()) {
        KeyTestFn |= 16;
        KeyFlagsFn |= 16;
        ReadKeyFn |= 16;
    }
}
