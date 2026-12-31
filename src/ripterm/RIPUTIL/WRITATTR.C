/* Select an EGA attribute register and write its value. */

unsigned char cdecl __outportb__(unsigned, unsigned char);
unsigned char cdecl __inportb__(unsigned);
extern int CrtStatus;  /* Crt status shared across routines */

/* Select an EGA attribute register and write its value. */
void far WriteAttr(char reg, char value)
{
    __inportb__(CrtStatus);
    __outportb__(960, reg);
    __outportb__(960, value);
}
