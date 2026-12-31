/* Build a key label with its shift prefixes. */

#include <string.h>

typedef struct {
    char far *name;
    unsigned long code;
} KeyLabel;

extern KeyLabel KeyNamePtr1[];
extern char MacroTxtShift[], MacroTxtCtrl[], MacroTxtAlt[];
extern char MacroFmtC[], MacroTxtNone[], MacroKeyNameBuf[];
extern int far toupper();
extern char far * far Format();

int far KeyName() { }

char far * far MacroKeyName(unsigned long key)
{
    unsigned ch;
    int index;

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
