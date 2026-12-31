/* Inset box. */

extern int far ClearField();

/* Local call target for BCC. The object joiner resolves RaisedBox in its own module. */
int far RaisedBox() { }

/* Handle inset box. Calls RaisedBox and ClearField. */
void far InsetBox(int x, int y, long corner)
{
    RaisedBox(x - 1, y - 1, (*(int *)(char *)&corner) + 1, (*(int *)((char
        *)&corner + 2)) + 1);
    ClearField(x, y, corner);
}
