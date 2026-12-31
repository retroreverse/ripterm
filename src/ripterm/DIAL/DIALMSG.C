/* Dial message. */

extern int DialY;
extern int DialX;

int far DialText() { }

void far DialMessage(long text)
{
    DialText(DialX + 88, DialY + 72, DialX + 475, DialY + 84, text);
}
