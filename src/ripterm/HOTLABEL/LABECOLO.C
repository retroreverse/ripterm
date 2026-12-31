/* Label colors. */

extern int LabelInk;  /* Label ink shared across routines */
extern int HotInk;  /* Shared by DrawLabel and LabelColors */

/* Handle label colors. Called by ShowButton. */
void far LabelColors(int normal, int hot)
{
    LabelInk = normal;
    HotInk = hot;
}
