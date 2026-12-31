/* Show each occurrence in the search color. */

#include <string.h>

extern void far outtextxy();
extern void far setcolor();
extern int far textwidth();
extern char far * far FindNoCase();
extern void far ColorText();

/* Show each occurrence in the search color. Calls ColorText and FindNoCase. */
void far HighlightText(int x, int y, char far *text, char far *hit,
                       char far *query)
{
    int length = strlen(query);  /* Result from strlen */
    int saved;

    if ((long)(unsigned)hit - (unsigned)text > 0) {
        saved = *hit;
        *hit = 0;
        ColorText(7, x, y, text);
        x += textwidth(text);
        *hit = saved;
    }
    text = hit;
    hit = text + length;
    saved = *hit;
    *hit = 0;
    ColorText(14, x, y, text);
    x += textwidth(text);
    *hit = saved;
    setcolor(7);
    if (*hit) {
        text = hit;
        hit = FindNoCase(text, query);
        if (!hit)
            outtextxy(x, y, text);
        else
            HighlightText(x, y, text, hit, query);
    }
}
