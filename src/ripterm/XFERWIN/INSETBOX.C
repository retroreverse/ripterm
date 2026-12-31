/* Inset box. */

extern int far ClearField();

int far RaisedBox() { }

void far InsetBox(int x, int y, long corner)
{
    RaisedBox(x - 1, y - 1, (*(int *)(char *)&corner) + 1, (*(int *)((char
        *)&corner + 2)) + 1);
    ClearField(x, y, corner);
}
