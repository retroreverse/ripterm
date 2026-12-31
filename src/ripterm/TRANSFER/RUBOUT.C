/* Rubout. */

extern int far TermChar(char);

void far Rubout(void)
{
    TermChar((char)8);
    TermChar((char)32);
    TermChar((char)8);
}
