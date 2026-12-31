/* Restore status. */

extern int StatusCovered;  /* Status covered shared across routines */
extern long StatusImage;  /* Shared by RestoreStatus and SaveStatus */
extern int MaxY;  /* Maximum y shared across routines */
extern int far putimage();

/* Restore status. Calls putimage. */
void far RestoreStatus(void)
{
    if (StatusImage && !StatusCovered) {
        putimage(0, MaxY - 13, StatusImage, 0);
        StatusCovered = 1;
    }
}
