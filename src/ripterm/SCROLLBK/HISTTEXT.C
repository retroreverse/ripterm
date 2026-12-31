/* History text. */

extern char far *WorkBuf;
extern int far outtextxy();
extern long far FindNoCase();
extern int far ColorText();

int far HighlightText() { }

void far HistoryText(int x, int y, char far *text)
{
    long pos;

    if (text && !!(*(signed char far *)text)) {
        if (!(*(signed char far *)(WorkBuf + 30000))) {
            outtextxy(x, y, text);
        } else {
            pos = FindNoCase(text, WorkBuf + 30000);
            if (!pos) {
                ColorText(7, x, y, text);
            } else {
                HighlightText(x, y, text, pos, WorkBuf + 30000);
            }
        }
    }
}
