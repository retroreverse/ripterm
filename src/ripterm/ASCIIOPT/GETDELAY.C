/* Get delays. */

extern int LineDelay;  /* Line delay shared across routines */
extern int CharacterDelay;  /* Character delay shared across routines */
extern char BlankLineMode;  /* Blank line mode shared across routines */
extern char LineDelayText[];  /* Line delay text shared across routines */
extern char CharDelayText[];  /* Character delay text shared across routines */
extern char AsciioptBlankExpansioState;  /* Shared by GetDelays and PutDelays */
extern char AsciioptFmtD[];  /* Format template for GetDelays */
extern char AsciioptBuf2[];  /* Working buffer used by EditDelays */
extern char AsciioptBuf[];  /* Working buffer used by EditDelays */
extern int far sprintf();
extern int far strcpy();

/* Get delays. Calls sprintf and strcpy. */
void far GetDelays(void)
{
    sprintf(LineDelayText, AsciioptFmtD, LineDelay);
    sprintf(CharDelayText, AsciioptFmtD, CharacterDelay);
    strcpy(AsciioptBuf, LineDelayText);
    strcpy(AsciioptBuf2, CharDelayText);
    AsciioptBlankExpansioState = (char)(!BlankLineMode);
}
