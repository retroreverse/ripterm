/* Label colors. */

extern int LabelInk;
extern int HotInk;

void far LabelColors(int normal, int hot)
{
    LabelInk = normal;
    HotInk = hot;
}
