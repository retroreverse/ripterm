/* Line number. */

extern char AsciiFmtLd[];  /* Format template for LineNumber */
extern long AsciiLine;  /* Shared by SendAsciiFile and LineNumber */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far outtextxy();
extern int far setfillstyle();
extern long far Format();

/* Format the line number for display. */
void far LineNumber(void)
{
    setfillstyle(1, 7);
    bar(MaxX - 112, MaxY - 13, MaxX - 50, MaxY - 5);
    outtextxy(MaxX - 112, MaxY - 13, Format(AsciiFmtLd, AsciiLine));
}
