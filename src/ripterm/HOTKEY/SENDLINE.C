/* Send line. */

extern char LineBreak[];
extern int far SendString();

void far SendLine(long text)
{
    SendString(text);
    SendString(LineBreak);
}
