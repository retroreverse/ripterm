/* Blank cell. */

extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far FillPanel();

/* Handle blank cell. Calls FillPanel. */
void far BlankCell(long point, int color)
{
    FillPanel(point, EditWidth, EditHeight + 1, color, color, 1);
}
