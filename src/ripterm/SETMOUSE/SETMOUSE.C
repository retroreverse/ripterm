/* Enable mouse services. */

extern int MouseInstalled;  /* Mouse installed shared across routines */

/* Set mouse installed to enabled. */
void far SetMouse(int enabled)
{
    MouseInstalled = enabled;
}
