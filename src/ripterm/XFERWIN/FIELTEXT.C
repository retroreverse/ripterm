/* Field text. */

extern int far ColorText();

/* Local call target for BCC. The object joiner resolves ClearField in its own module. */
int far ClearField() { }

/* Handle field text. Calls ClearField and ColorText. */
void far FieldText(int x, int y, long corner, long text)
{
    ClearField(x, y - 1, corner);
    ColorText(1, x, y, text);
}
