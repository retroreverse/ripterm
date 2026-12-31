/* Clear history view. */

extern int HistoryCols;  /* History cols shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far clearviewport();
extern int far setviewport();

/* Clear history view. Calls setviewport and clearviewport. */
void far ClearHistoryView(void)
{
    setviewport(0, HistoryCols, MaxX, MaxY, 1);
    clearviewport();
    setviewport(0, 0, MaxX, MaxY, 1);
}
