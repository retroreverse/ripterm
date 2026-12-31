/* Edit metrics. */

extern char EditlineTxtW[];
extern int EditWidth;
extern int EditHeight;
extern int far settextjustify();
extern int far settextstyle();
extern int far textheight();
extern int far textwidth();

void far EditMetrics(void)
{
    settextstyle(0, 0, 0);
    settextjustify(0, 0);
    EditHeight = textheight(EditlineTxtW);
    EditWidth = textwidth(EditlineTxtW);
}
