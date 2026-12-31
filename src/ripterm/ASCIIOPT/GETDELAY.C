/* Get delays. */

extern int LineDelay;
extern int CharacterDelay;
extern char BlankLineMode;
extern char LineDelayText[];
extern char CharDelayText[];
extern char AsciioptBlankExpansioState;
extern char AsciioptFmtD[];
extern char AsciioptBuf2[];
extern char AsciioptBuf[];
extern int far sprintf();
extern int far strcpy();

void far GetDelays(void)
{
    sprintf(LineDelayText, AsciioptFmtD, LineDelay);
    sprintf(CharDelayText, AsciioptFmtD, CharacterDelay);
    strcpy(AsciioptBuf, LineDelayText);
    strcpy(AsciioptBuf2, CharDelayText);
    AsciioptBlankExpansioState = (char)(!BlankLineMode);
}
