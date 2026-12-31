/* Edit a line and return the key that completed the field. */

extern int InsertMode, EditLineValue;  /* Used together in EditLine */
typedef char far *(far *InsertProc)();
extern int EditlineValue2;  /* Shared by EditKey and EditLine */
extern int EditCode;  /* Shared by EditKey and EditLine */
extern int EditImage;  /* Edit image shared across routines */
extern int EditLineValue3;  /* Referenced by EditLine */
extern char EditlineFmtS[];  /* Format template for EditLine */
extern char EditlineTxtTextTooWideFit[];  /* Display text for EditLine */
#include <ctype.h>
extern int MaxX;  /* Maximum x shared across routines */
extern int EditWidth;  /* Edit width shared across routines */
extern int far bioskey();
extern int far moveto();
extern int far movmem();
extern int far setmem(char far *, int, char);
extern int far settextjustify();
extern int far settextstyle();
extern int far strcpy();
extern int far strlen();
extern int far KeyClick();
extern int far CallHelp();
extern int far ShowMouse();
extern int far HideMouse();
extern int far Message();
extern int far EditChar();
extern int far MoveCaret();
extern int far EditCaret();
extern int far BlankCell();
extern int far EditKey();
extern int far EditPrintf();
extern int far PaintEdit();

/* Edit a line and return the key that completed the field. Called by DoDialog and Prompt. */
int far EditLine(int x, int y, int type, int advance, int mode, int allowEmpty,
                 char far *line, int limit, long colors, long normal,
                 long check, int help)
{
    int ch, scan;  /* Result from EditKey, Scan code */
    int length;  /* Data length */
    int result;  /* Dispatch selector */
    int pos = 0;  /* Result from strlen */
    char far *paste = 0;  /* Paste */
    char far *insert = 0;  /* Insert */
    char saved[128];
    char blank[256];  /* Passed to setmem */

    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    do {
        if ((x + (limit * EditWidth)) > MaxX) {
            return -3;
        }
        strcpy(saved, line);
        setmem(blank, 255, (char)32);
        blank[255] = 0;
        if (!mode) {
            (*(char *)&blank[limit + 1]) = 0;
        } else {
            (*(char *)&blank[limit]) = 0;
        }
        HideMouse();
        PaintEdit(x, y, colors, blank);
        moveto(x, y);
        if ((pos = strlen(line))) {
            PaintEdit(x, y, colors, line);
        }
        length = pos;
        for (;;) {
            EditCaret(x + (pos * EditWidth), y);
            for (;;) {
            readKey:
                if (paste && (*(char far *)paste) != 0) {
                    ch = (*(signed char far *)paste);
                    paste++;
                    EditCode = 0;
                    scan = 0;
                } else {
                    paste = (char far *)0L;
                    scan = ((ch = EditKey()) >> 8) & 255;
                    ch = ch & 255;
                }
                if (scan != 59) {
                    break;
                }
                CallHelp(help);
                settextstyle(0, 0, 0);
                settextjustify(0, 0);
            }
            if (ch == 8) {
                EditCaret(x + (pos * EditWidth), y);
                if (!pos) {
                    if (advance) {
                        ShowMouse();
                        goto backTab;
                    }
                    EditCaret(x + (pos * EditWidth), y);
                    KeyClick();
                    goto readKey;
                }
                if (pos < length) {
                    movmem(line + pos, line + pos - 1,
                           (strlen(line + pos)) + 1);
                    pos--;
                    length--;
                    goto redraw;
                }
                BlankCell(x + ((pos - 1) * EditWidth), y + 1,
                          (*(int *)((char *)&colors + 2)));
                moveto(x + ((pos - 1) * EditWidth), y);
                pos--;
                (*(char far *)(line + pos)) = 0;
                length--;
            } else {
                if (scan == 15 || scan == 28) {
                    if (!length) {
                        if (!allowEmpty) {
                            if (EditlineValue2) {
                                bioskey(0);
                            }
                            KeyClick();
                            goto readKey;
                        }
                        MoveCaret(x, y, pos, normal, mode, limit, line);
                        ShowMouse();
                        if (scan == 28) {
                            goto accept;
                        }
                        if (bioskey(2) & 3)
                            return -2;
                        else
                            return -1;
                    }
                    MoveCaret(x, y, pos, normal, mode, limit, line);
                    if (scan == 15) {
                        ShowMouse();
                        if (bioskey(2) & 3)
                            return -2;
                        else
                            return -1;
                    }
                    ShowMouse();
                    goto accept;
                }
                if (scan == 75 && ch != 52) {
                    if (!pos) {
                        KeyClick();
                        goto readKey;
                    }
                    EditCaret(x + (pos * EditWidth), y);
                    pos--;
                } else {
                    if (scan == 77 && ch != 54) {
                        if (pos == length) {
                            KeyClick();
                            goto readKey;
                        }
                        EditCaret(x + (pos * EditWidth), y);
                        pos++;
                    } else {
                        if (scan == 71 && ch != 55) {
                            if (!pos) {
                                KeyClick();
                                goto readKey;
                            }
                            EditCaret(x + (pos * EditWidth), y);
                            pos = 0;
                        } else {
                            if (scan == 79 && ch != 49) {
                                if (pos == length) {
                                    KeyClick();
                                    goto readKey;
                                }
                                EditCaret(x + (pos * EditWidth), y);
                                pos = length;
                            } else {
                                if (scan == 82 && ch != 48) {
                                    EditCaret(x + (pos * EditWidth), y);
                                    EditImage = !EditImage;
                                } else {
                                    if (scan != 83 || ch == 46) {
                                        break;
                                    }
                                    if (length == pos) {
                                        KeyClick();
                                        goto readKey;
                                    }
                                    EditCaret(x + (pos * EditWidth), y);
                                    length--;
                                    movmem(line + pos + 1, line + pos,
                                           (strlen(line + pos + 1)) + 1);
                                redraw:
                                    EditPrintf(x + (pos * EditWidth), y,
                                               colors, EditlineFmtS,
                                               line + pos);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (ch == 27) {
            strcpy(line, saved);
            MoveCaret(x, y, pos, normal, mode, limit, line);
            if (EditCode & 4) {
                EditLineValue3 = 1;
                ShowMouse();
                return 2;
            }
            ShowMouse();
            return 2;
        }
        if (check &&
            (result = ((int(far *)())check)(line, pos, limit, scan, ch))) {
            switch (result) {
            case 1:
                goto finish;
            case 2:
                goto cancel;
            case 3:
                continue;
            default:
                goto readKey;
            }
        }
        goto insertText;
    } while (1);
finish:
    if (!length) {
        if (!allowEmpty) {
            KeyClick();
            goto readKey;
        }
        MoveCaret(x, y, pos, normal, mode, limit, line);
    } else {
        MoveCaret(x, y, pos, normal, mode, limit, line);
        if (scan == 15) {
            ShowMouse();
            if (bioskey(2) & 3) {
            backTab:
                return -2;
            } else
                return -1;
        }
        ShowMouse();
        return 1;
        {
        cancel:
            strcpy(line, saved);
            MoveCaret(x, y, pos, normal, mode, limit, line);
            if (EditCode & 4) {
                EditLineValue3 = 1;
            }
            ShowMouse();
            return 2;
        insertText:
            if ((InsertMode | EditLineValue) &&
                (insert = (*(InsertProc *)&InsertMode)(ch, scan, EditCode))) {
                if (((unsigned)(strlen((paste = insert)))) <=
                    (limit - length)) {
                    goto readKey;
                }
                Message(-1, EditlineTxtTextTooWideFit);
                paste = (char far *)0L;
                goto readKey;
            }
            if (ch <= 0) {
                goto badKey;
            }
            if (type == 3) {
                if (!(EditChar(mode, ch, line, (char far *)&length,
                               (char far *)&pos, limit, advance, x, y, colors,
                               normal))) {
                    goto readKey;
                } else {
                    ShowMouse();
                    return 1;
                }
            } else {
                if (type != 1) {
                    goto readKey;
                }
                if (ch < 32 || ch > 127 || !isdigit(ch)) {
                    KeyClick();
                    goto readKey;
                }
                if (!(EditChar(mode, ch, line, (char far *)&length,
                               (char far *)&pos, limit, advance, x, y, colors,
                               normal))) {
                    goto readKey;
                }
            }
        }
    }
    ShowMouse();
accept:
    return 1;
badKey:
    KeyClick();
    goto readKey;
}
