/* Enter a character, shifting the rest of the line in insert mode. */

extern int EditWidth, EditImage;  /* Used together in EditCaret */
extern char EditlineFmtS2[], EditlineFmtC[];  /* Used together in EditChar */
extern int far strlen();
extern void far movmem();
extern void far KeyClick();
extern void far EditCaret();
extern void far EditPrintf();
extern void far ShowEdit();

/* Enter a character, shifting the rest of the line in insert mode. Called by EditLine. */
int far EditChar(int mode, char ch, char far *line, int far *length,
                 int far *pos, int limit, int advance, int x, int y, int ink,
                 int paper, int text, int background)
{
    int atEnd;  /* At end */

    if (*pos == *length)
        atEnd = 1;
    else
        atEnd = 0;
    if (*pos == limit) {
        KeyClick();
        return 0;
    }
    EditCaret(x + *pos * EditWidth, y);
    if (EditImage && *pos < *length) {
        if (*length == limit) {
            KeyClick();
            (*pos)--;
            (*length)--;
        } else {
            movmem(line + *pos, line + *pos + 1, strlen(line + *pos) + 1);
            line[*pos] = ch;
            EditPrintf(x + *pos * EditWidth, y, ink, paper, EditlineFmtS2,
                       line + *pos);
        }
    } else {
        line[*pos] = ch;
        if (*pos == *length)
            line[*pos + 1] = 0;
        EditPrintf(x + *pos * EditWidth, y, ink, paper, EditlineFmtC,
                   line[*pos] = ch);
    }
    if (++*pos == limit && advance == 1) {
        ShowEdit(x, y, text, background, !mode ? limit + 1 : limit, line);
        return 1;
    }
    EditCaret(x + *pos * EditWidth, y);
    if (EditImage || atEnd)
        (*length)++;
    return 0;
}
