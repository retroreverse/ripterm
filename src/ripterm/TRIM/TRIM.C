/* Strip surrounding spaces. */

extern int far TrimRight();
extern int far TrimLeft();

/* Trim. Calls TrimRight and TrimLeft. */
long far Trim(long text)
{
    TrimRight(text);
    TrimLeft(text);
    return text;
}
