/* Clear clipboard. */

extern int ClipReady;
extern int ClipWidth;
extern int ClipHeight;

void far ClearClipboard(void)
{
    ClipReady = 0;
    ClipWidth = 0;
    ClipHeight = 0;
}
