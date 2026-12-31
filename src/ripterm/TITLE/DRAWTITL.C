/* Draw title. */

extern int far moveto();
extern int far outtext();
extern int far setcolor();
extern int far settextjustify();
extern int far settextstyle();
extern int far RaiseEdge();
extern int far SunkenRim();
extern int far Panel();

/* Local call target for BCC. The object joiner resolves TitleRect in its own module. */
int far TitleRect() { }

/* Draw title. Uses TitleRect and SunkenRim. */
void far DrawTitle(long window, long flags, int title, int mode, int flags2)
{
    int temp;
    int temp2;
    int temp3;
    int temp4;

    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    TitleRect(window, title, 0, (char far *)&temp, (char far *)&temp2, (char
        far *)&temp3, (char far *)&temp4);
    Panel(temp, temp2, temp3, temp4, flags2, flags2, 1);
    RaiseEdge(temp, temp2, temp3, temp4, 4, 3);
    SunkenRim(temp - 5, temp2 - 4, temp3 + 5, temp4 + 4);
    moveto(temp + 5, temp4 - 2);
    setcolor(mode);
    outtext(flags);
}
