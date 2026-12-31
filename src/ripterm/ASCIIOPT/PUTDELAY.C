/* Put delays. */

extern int LineDelay;
extern int CharacterDelay;
extern char BlankLineMode;
extern char LineDelayText[];
extern char CharDelayText[];
extern char AsciioptBlankExpansioState;
extern int far atol();

void far PutDelays(void)
{
    LineDelay = atol(LineDelayText);
    CharacterDelay = atol(CharDelayText);
    BlankLineMode = (char)(!AsciioptBlankExpansioState);
}
