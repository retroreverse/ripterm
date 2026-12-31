/* Line number. */

extern char AsciiFmtLd[];
extern long AsciiLine;
extern int MaxY;
extern int MaxX;
extern int far bar();
extern int far outtextxy();
extern int far setfillstyle();
extern long far Format();

void far LineNumber(void)
{
    setfillstyle(1, 7);
    bar(MaxX - 112, MaxY - 13, MaxX - 50, MaxY - 5);
    outtextxy(MaxX - 112, MaxY - 13, Format(AsciiFmtLd, AsciiLine));
}
