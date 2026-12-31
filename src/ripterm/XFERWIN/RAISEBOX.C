/* Raised box. */

/* Local call target for BCC. The object joiner resolves ShadeBox in its own module. */
int far ShadeBox() { }

/* Handle raised box. Calls ShadeBox. */
void far RaisedBox(long start, long corner)
{
    ShadeBox(start, corner, 15, 8, 7);
}
