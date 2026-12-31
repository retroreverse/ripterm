/* Field text. */

extern int far ColorText();

int far ClearField() { }

void far FieldText(int x, int y, long corner, long text)
{
    ClearField(x, y - 1, corner);
    ColorText(1, x, y, text);
}
