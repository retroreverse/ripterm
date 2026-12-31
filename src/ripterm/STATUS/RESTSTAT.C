/* Restore status. */

extern int StatusCovered;
extern long StatusImage;
extern int MaxY;
extern int far putimage();

void far RestoreStatus(void)
{
    if (StatusImage && !StatusCovered) {
        putimage(0, MaxY - 13, StatusImage, 0);
        StatusCovered = 1;
    }
}
