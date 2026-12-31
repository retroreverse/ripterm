/* Build a key label with its shift prefixes. */

#include <string.h>

typedef struct {
    char far *name;  /* Name string */
    unsigned long code;  /* Operation code */
} KeyLabel;

extern KeyLabel KeyNamePtr1[];  /* Referenced by MacroKeyName */
extern char MacroTxtShift[], MacroTxtCtrl[], MacroTxtAlt[];  /* Used together in MacroKeyName */
extern char MacroFmtC[], MacroTxtNone[], MacroKeyNameBuf[];  /* Used together in MacroKeyName */
extern int far toupper();
extern char far * far Format();

/* Local call target for BCC. The object joiner resolves KeyName in its own module. */
int far KeyName() { }

/* Build a key label with its shift prefixes. Return MacroKeyNameBuf. */
char far * far MacroKeyName(unsigned long key)
{
    unsigned ch;  /* Result from toupper */
    int index;  /* Result from KeyName */

    MacroKeyNameBuf[0] = 0;
    if ((index = KeyName(key)) != -1) {
        if (key & 0x10000L)
            strcat(MacroKeyNameBuf, MacroTxtShift);
        if (key & 0x20000L)
            strcat(MacroKeyNameBuf, MacroTxtCtrl);
        if (key & 0x40000L)
            strcat(MacroKeyNameBuf, MacroTxtAlt);
        strcat(MacroKeyNameBuf, KeyNamePtr1[index].name);
    } else {
        ch = (unsigned)key & 255;
        ch = toupper(ch);
        if (ch >= 'A' && ch <= 'Z') {
            if (key & 0x10000L)
                strcat(MacroKeyNameBuf, MacroTxtShift);
            if (key & 0x20000L)
                strcat(MacroKeyNameBuf, MacroTxtCtrl);
            if (key & 0x40000L)
                strcat(MacroKeyNameBuf, MacroTxtAlt);
            strcat(MacroKeyNameBuf, Format(MacroFmtC, ch));
        } else {
            strcpy(MacroKeyNameBuf, MacroTxtNone);
        }
    }
    return MacroKeyNameBuf;
}
