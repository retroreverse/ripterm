/* System face. */

extern int far settextstyle();

/* Handle system face. Calls settextstyle. */
void far SystemFace(void)
{
    settextstyle(0, 0, 0);
}
