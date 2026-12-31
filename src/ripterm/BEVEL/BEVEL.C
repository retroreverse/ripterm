/* Bevel. */

extern int far line();
extern int far setcolor();
extern int far setfillstyle();
extern int far setlinestyle();
extern int far setwritemode();
extern int far FillQuad();

/* Handle bevel. Calls FillQuad. */
void far Bevel(int start, int corner, int width, int height, int light, int
    dark, int face, int inset, int pos, int pos2)
{
    setlinestyle(0, 0, 1);
    setwritemode(0);
    setcolor(face);
    setfillstyle(1, face);
    FillQuad(start - light, corner - dark, width + light, corner - dark,
        width + pos2, corner - pos2, start - pos2, corner - pos2);
    FillQuad(start - light, corner - dark, start - pos2, corner - pos2, start
        - pos2, height + pos2, start - light, height + dark);
    setcolor(inset);
    setfillstyle(1, inset);
    FillQuad(start - light, height + dark, start - pos2, height + pos2, width
        + pos2, height + pos2, width + light, height + dark);
    FillQuad(width + light, height + dark, width + light, corner - dark,
        width + pos2, corner - pos2, width + pos2, height + pos2);
    setcolor(pos);
    line(start - light, corner - dark, start - pos2, corner - pos2);
    line(width + light, corner - dark, width + pos2, corner - pos2);
    line(start - light, height + dark, start - pos2, height + pos2);
    line(width + light, height + dark, width + pos2, height + pos2);
}
