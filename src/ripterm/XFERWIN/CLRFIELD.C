/* Clear field. */

extern int far bar();
extern int far setfillstyle();

/* Clear field. Calls setfillstyle and bar. */
void far ClearField(long start, long corner)
{
    setfillstyle(1, 7);
    bar(start, corner);
    setfillstyle(1, 7);
}
