/* Draw a line of help text and collect its links. */

void __emit__(unsigned char, ...);
extern char LinkMark[];  /* Referenced by HelpLine */
extern char LinkFormat[];  /* Referenced by HelpLine */
extern char _ctype[];  /* Ctype shared across routines */
extern int far outtextxy();
extern int far setcolor();
extern int far sscanf();
extern long far strstr();
extern int far strtol();
extern int far textwidth();
extern int far ColorText();

/* Local call target for BCC. The object joiner resolves AddLink in its own module. */
int far AddLink() { }
/* Local call target for BCC. The object joiner resolves HelpFrame in its own module. */
int far HelpFrame() { }

/* Draw a line of help text and collect its links. Uses ColorText and AddLink. */
void far HelpLine(int x, int y, long text)
{
    int fields;  /* Result from sscanf */
    char far *mark;  /* Result from strstr */
    char far *end;  /* Result from strstr */
    char far *run;  /* Passed to textwidth */
    int link;  /* Result from strtol */
    int left;  /* Left */
    int top;  /* Top */
    int right;  /* Right */
    int bottom;  /* Bottom */
    int xPos;  /* Passed to HelpFrame */
    int yPos;  /* Y position */
    char tail[2];  /* Queue tail */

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
