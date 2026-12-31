/* Enable mouse services. */

extern int MouseInstalled;

void far SetMouse(int enabled)
{
    MouseInstalled = enabled;
}
