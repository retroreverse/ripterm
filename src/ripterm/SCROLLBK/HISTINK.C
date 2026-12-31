/* History ink. */

extern int far setcolor();
extern int far JustifyLeft();
extern int far SystemFace();

void far HistoryInk(int ink)
{
    SystemFace();
    JustifyLeft();
    setcolor(ink);
}
