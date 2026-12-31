/* Clear field. */

extern int far bar();
extern int far setfillstyle();

void far ClearField(long start, long corner)
{
    setfillstyle(1, 7);
    bar(start, corner);
    setfillstyle(1, 7);
}
