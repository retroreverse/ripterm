/* Window animation switch. */

extern int ZoomEnabled;  /* Zoom enabled shared across routines */

/* Set zoom enabled to enabled. */
void far SetZoom(int enabled)
{
    ZoomEnabled = enabled;
}
