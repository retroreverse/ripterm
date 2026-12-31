/* Solid pen. */

extern int far setlinestyle();
extern int far setwritemode();

/* Handle solid pen. Calls setwritemode and setlinestyle. */
void far SolidPen(void)
{
    setwritemode(0);
    setlinestyle(0, 0, 1);
}
