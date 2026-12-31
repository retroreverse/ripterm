/* Clear history view. */

extern int HistoryCols;
extern int MaxY;
extern int MaxX;
extern int far clearviewport();
extern int far setviewport();

void far ClearHistoryView(void)
{
    setviewport(0, HistoryCols, MaxX, MaxY, 1);
    clearviewport();
    setviewport(0, 0, MaxX, MaxY, 1);
}
