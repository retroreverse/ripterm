/* Dial text. */

extern int far bar();
extern int far moveto();
extern int far outtext();
extern int far setcolor();
extern int far setfillstyle();
extern int far JustifyLeft();
extern int far SystemFace();

/* Handle dial text. Calls SystemFace and JustifyLeft. */
void far DialText(int value, int count, long target, long source)
{
    setfillstyle(1, 7);
    SystemFace();
    JustifyLeft();
    setcolor(1);
    bar(value, count, target);
    moveto(value + 3, count + 3);
    outtext(source);
}
