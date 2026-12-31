/* Get macro key. */

extern int far bioskey();

long far PeekMacroKey() { }

long far GetMacroKey(void)
{
    long result;

    result = 0L;
    do {
    } while (!(result = PeekMacroKey()));
    bioskey(0);
    return result;
}
