/* Mark button. */

extern int far rectangle();

void far MarkButton(char far *button, int state)
{
    rectangle((*(long far *)button), (*(long far *)(button + 4)));
    (*(int far *)(button + 55)) = state;
}
