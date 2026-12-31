/* Collect ANSI parameters and dispatch the escape sequence. */

#include <ctype.h>
#include <dos.h>

extern int far *EscapeBuf;  /* Working buffer used by DoEscape */
extern unsigned EscapeState, EscapeFlag;  /* Used together in ReadEscape */
extern int EscapeLen, EscapeIndex;  /* Used together in DoEscape */
extern void far DoEscape();
extern void far strcpy();

/* Collect ANSI parameters and dispatch the escape sequence. Called by TermChar. */
int far ReadEscape(char far *text)
{
    int ch, value;  /* Passed to isdigit */
    char far *p;

    if (*text == 24 || *text == 26)
        return 1;
    strcpy(EscapeState, EscapeFlag, text);
    p = MK_FP(EscapeFlag, EscapeState);
    if (*p == 27) {
        EscapeLen = EscapeIndex = **(char far **)&EscapeState = 0;
        if (!*++p)
            return 0;
        if (*p == '[') {
            EscapeLen = EscapeIndex = 0;
            if (!*++p)
                return 0;
            if (isdigit(ch = *p)) {
                while (*p != 0 && isdigit(ch)) {
                    value = 0;
                    while (*p != 0 && isdigit(ch = *p)) {
                        value *= 10;
                        value += ch - '0';
                        p++;
                    }
                    if (EscapeLen == 20)
                        return 1;
                    EscapeBuf[EscapeLen] = value;
                    EscapeLen++;
                    if (!(ch = *p))
                        return 0;
                    if (*p == ';') {
                        if (!*++p)
                            return 0;
                        if (isdigit(ch = *p))
                            continue;
                        EscapeIndex = ch;
                        DoEscape(0);
                        return 2;
                    }
                    EscapeIndex = ch;
                    DoEscape(0);
                    return 2;
                }
                if (!ch)
                    return 0;
                if (EscapeIndex)
                    goto incomplete;
                EscapeIndex = ch;
                DoEscape(0);
                return 2;
            }
            if (*p == '?') {
                if (!*++p)
                    return 0;
                if (isdigit(ch = *p)) {
                    while (*p != 0 && isdigit(ch)) {
                        value = 0;
                        while (*p != 0 && isdigit(ch = *p)) {
                            value *= 10;
                            value += ch - '0';
                            p++;
                        }
                        if (EscapeLen == 20)
                            return 1;
                        EscapeBuf[EscapeLen] = value;
                        EscapeLen++;
                        if (!(ch = *p))
                            return 0;
                        if (*p == ';') {
                            if (!*++p)
                                return 0;
                            if (isdigit(ch = *p))
                                continue;
                            EscapeIndex = ch;
                            DoEscape(1);
                            return 2;
                        }
                        EscapeIndex = ch;
                        DoEscape(1);
                        return 2;
                    }
                    goto incomplete;
                }
                return 1;
            }
            if (*p == '=') {
                if (!*++p)
                    return 0;
                if (isdigit(ch = *p)) {
                    while (*p != 0 && isdigit(ch)) {
                        value = 0;
                        while (*p != 0 && isdigit(ch = *p)) {
                            value *= 10;
                            value += ch - '0';
                            p++;
                        }
                        if (EscapeLen == 20)
                            return 1;
                        EscapeBuf[EscapeLen] = value;
                        EscapeLen++;
                        if (!(ch = *p))
                            return 0;
                        if (*p == ';') {
                            if (!*++p)
                                return 0;
                            if (isdigit(ch = *p))
                                continue;
                            EscapeIndex = ch;
                            DoEscape(5);
                            return 2;
                        }
                        EscapeIndex = ch;
                        DoEscape(5);
                        return 2;
                    }
                    goto incomplete;
                }
                return 1;
            }
            if (*p == ';') {
                EscapeBuf[0] = 0;
                EscapeLen = 1;
                p++;
                while (*p != 0 && isdigit(**(char far **)&p)) {
                    value = 0;
                    while (*p != 0 && isdigit(ch = *p)) {
                        value *= 10;
                        value += ch - '0';
                        p++;
                    }
                    if (EscapeLen == 20)
                        return 1;
                    EscapeBuf[EscapeLen] = value;
                    EscapeLen++;
                    if (!(ch = *p))
                        return 0;
                    if (*p == ';') {
                        if (!*++p)
                            return 0;
                        if (isdigit(ch = *p))
                            continue;
                        EscapeIndex = ch;
                        DoEscape(0);
                        return 2;
                    }
                    EscapeIndex = ch;
                    DoEscape(0);
                    return 2;
                }
                if (!(ch = *p))
                    return 0;
                if (EscapeIndex)
                    goto incomplete;
                EscapeIndex = ch;
                DoEscape(0);
                return 2;
            }
            EscapeIndex = ch;
            DoEscape(0);
            return 2;
        }
        if (*p == '(') {
            EscapeLen = EscapeIndex = 0;
            if (!*++p)
                return 0;
            EscapeIndex = *p;
            DoEscape(3);
            return 2;
        }
        if (*p == ')') {
            EscapeLen = EscapeIndex = 0;
            if (!*++p)
                return 0;
            EscapeIndex = *p;
            DoEscape(4);
            return 2;
        }
        EscapeIndex = *p;
        EscapeLen = 0;
        DoEscape(2);
        return 2;
    }

incomplete:
    return 0;
}
