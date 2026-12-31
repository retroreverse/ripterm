/* Edit metrics. */

extern char EditlineTxtW[];  /* Display text for EditMetrics */
extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far settextjustify();
extern int far settextstyle();
extern int far textheight();
extern int far textwidth();

/* Edit metrics. Uses settextstyle and textwidth. */
void far EditMetrics(void)
{
    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    EditHeight = textheight(EditlineTxtW);
    EditWidth = textwidth(EditlineTxtW);
}
