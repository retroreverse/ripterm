/* Justify left. */

extern int far settextjustify();

/* Handle justify left. Calls settextjustify. */
void far JustifyLeft(void)
{
    settextjustify(0, 2);
}
