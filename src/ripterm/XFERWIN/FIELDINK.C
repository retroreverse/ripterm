/* Field ink. */

extern int far setcolor();

/* Handle field ink. Calls setcolor. */
void far FieldInk(void)
{
    setcolor(1);
}
