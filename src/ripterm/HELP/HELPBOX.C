/* Draw a frame or divider on a help page. */

extern double HelpFrameValue;  /* Referenced by HelpFrame */
extern void setcolor(int), setlinestyle(int, unsigned, int);
extern void rectangle(int, int, int, int), line(int, int, int, int);
extern void RaiseEdge(int, int, int, int, int, int);
extern void DrawFrame(int, int, int, int, int, int);
extern void RaisedCorners(int, int, int, int);

/* Draw a frame or divider on a help page. Uses RaiseEdge and RaisedCorners. */
void HelpFrame(int style, int width, int x, int y, int right, int bottom)
{
    int inset;  /* Inset */

    setcolor(0);
    inset = width * HelpFrameValue;
    switch (style) {
    case 0:
        rectangle(x, y, right, bottom);
        rectangle(x + inset, y + width, right - inset, bottom - width);
        break;
    case 1:
        rectangle(x, y, right, bottom);
        line(right + 1, y + 1, right + 1, bottom + 1);
        line(right + 2, y + 1, right + 2, bottom + 1);
        line(x + 1, bottom + 1, right + 2, bottom + 1);
        break;
    case 2:
        RaiseEdge(x, y, right, bottom, inset, width);
        break;
    case 3:
        DrawFrame(x, y, right, bottom, inset, width);
        break;
    case 4:
        RaisedCorners(x, y, right, bottom);
        break;
    case 5:
        setcolor(8);
        line(x, y, right, bottom);
        setcolor(15);
        line(x, y + 1, right, bottom + 1);
        setcolor(0);
        break;
    case 6:
        setlinestyle(0, 0, width);
        setcolor(0);
        line(x, y, right, bottom);
        setlinestyle(0, 0, 1);
    }
}
