/* Distribute spare pixels between words on a justified line. */

extern void far moveto(), moverel(), outtext();
extern int far textwidth(), Indent(), CountWords();
extern char far * far WordEnd(), far * far SkipSpaces();

/* Distribute spare pixels between words on a justified line. Called by WrapText. */
void far DrawWords(int x, int y, int width, int justify, char far *text)
{
    register int used;  /* Used */
    int space, extra;  /* Extra */
    int words, step;  /* Result from CountWords, Passed to moverel */
    char far *end, far *word;  /* Result from WordEnd, Passed to WordEnd */
    double gap;  /* Gap */

    used = 0;
    moveto(x, y);
    if (!justify || Indent(text) || (words = CountWords(text)) < 2) {
        outtext(text);
        return;
    }
    space = width - textwidth(text) + 1;
    word = text;
    end = WordEnd(word);
    gap = (double)space / (words - 1);
    if (words == 2) {
        *end = 0;
        outtext(word);
        moverel(space, 0);
        *end = ' ';
        outtext(end);
        return;
    }
    for (space = 0; words - 1 > space; space++) {
        *end = 0;
        step = (int)gap;
        used += step;
        outtext(word);
        extra = (int)((space + 1) * gap);
        if (extra > used) {
            extra -= used;
            used += extra;
            step += extra;
        }
        moverel(step, 0);
        *end = ' ';
        word = end;
        end = WordEnd(SkipSpaces(word));
    }
    outtext(word);
}
