/* Get macro key. */

extern int far bioskey();

/* Local call target for BCC. The object joiner resolves PeekMacroKey in its own module. */
long far PeekMacroKey() { }

/* Get macro key. Calls PeekMacroKey. */
long far GetMacroKey(void)
{
    long result;  /* Result from PeekMacroKey */

    result = 0L;
    do {
    } while (!(result = PeekMacroKey()));
    bioskey(0);
    return result;
}
