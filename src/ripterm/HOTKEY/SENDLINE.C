/* Send line. */

extern char LineBreak[];  /* Referenced by SendLine */
extern int far SendString();

/* Send line. Calls SendString. */
void far SendLine(long text)
{
    SendString(text);
    SendString(LineBreak);
}
