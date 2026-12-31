/* Justify left. */

extern int far settextjustify();

void far JustifyLeft(void)
{
    settextjustify(0, 2);
}
