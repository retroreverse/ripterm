/* Draw a line of help text and collect its links. */

void __emit__(unsigned char, ...);
extern char LinkMark[];
extern char LinkFormat[];
extern char _ctype[];
extern int far outtextxy();
extern int far setcolor();
extern int far sscanf();
extern long far strstr();
extern int far strtol();
extern int far textwidth();
extern int far ColorText();

int far AddLink() { }
int far HelpFrame() { }

void far HelpLine(int x, int y, long text)
{
    int fields;
    char far *mark;
    char far *end;
    char far *run;
    int link;
    int left;
    int top;
    int right;
    int bottom;
    int xPos;
    int yPos;
    char tail[2];

    if (!(mark = (char far *)strstr(text, LinkMark))) {
        ColorText(0, x, y, text);
    } else {
        run = (*(char far * *)&text);
        for (;;) {
            goto scanText;
        startLink:;
            setcolor(0);
            (*(char far *)mark) = 0;
            (*(int *)(char *)&mark)++;
            if ((*(char far *)run) != 0) {
                outtextxy(x, y, run);
                x += textwidth(run);
            }
            if (!(end = (char far *)strstr(mark, LinkMark))) {
                fields = sscanf(mark, LinkFormat, (char far *)&xPos, (char
                    far *)&yPos, (char far *)&left, (char far *)&top, (char
                    far *)&right, (char far *)&bottom, tail);
                if (fields) {
                    if (fields == 6 && (xPos >= 0 || yPos > 0) && left > 0 &&
                        top > 0 && right >> 0 && bottom >> 0) {
                        HelpFrame(xPos, yPos, left, top, right, bottom);
                        goto endLine;
                    }
                    if (fields == (-1)) {
                        __emit__(235, 0);  /* I/O delay */
                    }
                }
                outtextxy(x, y, mark);
                AddLink(mark, 0, x, y);
                goto endLine;
            }
            if ((*(long *)&end) != (*(long *)&mark)) {
                break;
            }
            ColorText(0, x, y, LinkMark);
            x += textwidth(LinkMark);
            run = mark + 1;  /* a doubled mark prints once */
        }
        (*(char far *)end) = 0;
        (*(int *)(char *)&end)++;
        run = end;
        setcolor(1);
        link = 0;
        if ((((_ctype + 1)[(*(signed char far *)end)]) & 2) != 0) {
            link = strtol(end, (char far *)&run, 10);
            end = run;
        }
        fields = sscanf(mark, LinkFormat, (char far *)&xPos, (char far
            *)&yPos, (char far *)&left, (char far *)&top, (char far *)&right,
            (char far *)&bottom, tail);
        if (fields) {
            if (fields == 6 && (xPos >= 0 || yPos > 0) && left > 0 && top > 0
                && right >> 0 && bottom >> 0) {
                HelpFrame(xPos, yPos, left, top, right, bottom);
                goto advance;
            }
            if (fields == (-1)) {
                __emit__(235, 0);  /* I/O delay */
            }
        }
        outtextxy(x, y, mark);
        AddLink(mark, link, x, y);
    advance:;
        x += textwidth(mark);
    scanText:;
        if ((mark = (char far *)strstr(run, LinkMark))) {
            goto startLink;
        }
    endLine:;
        setcolor(0);
        if ((*(char far *)run) != 0) {
            outtextxy(x, y, run);
        }
    }
}
