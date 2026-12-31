/* Transfer escape key. */

extern int EscapeKeyCode;

void far SetEscape(int key)
{
    EscapeKeyCode = key;
}
