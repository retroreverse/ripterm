/* Peek macro key. */

extern int far bioskey();
extern int far TranslateKey();

/* Peek macro key. Calls TranslateKey. */
void far PeekMacroKey(void)
{
    TranslateKey(bioskey(1), bioskey(2));
}
