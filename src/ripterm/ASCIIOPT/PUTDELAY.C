/* Put delays. */

extern int LineDelay;  /* Line delay shared across routines */
extern int CharacterDelay;  /* Character delay shared across routines */
extern char BlankLineMode;  /* Blank line mode shared across routines */
extern char LineDelayText[];  /* Line delay text shared across routines */
extern char CharDelayText[];  /* Character delay text shared across routines */
extern char AsciioptBlankExpansioState;  /* Shared by GetDelays and PutDelays */
extern int far atol();

/* Put delays. Calls atol. */
void far PutDelays(void)
{
    LineDelay = atol(LineDelayText);
    CharacterDelay = atol(CharDelayText);
    BlankLineMode = (char)(!AsciioptBlankExpansioState);
}
