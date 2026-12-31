/* History ink. */

extern int far setcolor();
extern int far JustifyLeft();
extern int far SystemFace();

/* Handle history ink. Calls SystemFace and JustifyLeft. */
void far HistoryInk(int ink)
{
    SystemFace();
    JustifyLeft();
    setcolor(ink);
}
