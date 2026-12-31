/* Clear clipboard. */

extern int ClipReady;  /* Clip ready shared across routines */
extern int ClipWidth;  /* Clip width shared across routines */
extern int ClipHeight;  /* Clip height shared across routines */

/* Clear clipboard. Called by LoadClipboard. */
void far ClearClipboard(void)
{
    ClipReady = 0;
    ClipWidth = 0;
    ClipHeight = 0;
}
