/* Keep the covered strip for use when the bar closes. */

extern int StatusCovered;  /* Status covered shared across routines */
extern long StatusImage;  /* Shared by RestoreStatus and SaveStatus */
extern int SaveStatusValue;  /* Referenced by SaveStatus */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far imagesize();
extern long far GetMemory();
extern int far GetImage();

/* Keep the covered strip for use when the bar closes. Calls GetMemory and GetImage. */
void far SaveStatus(int height)
{
    if (!StatusImage) {
        SaveStatusValue = imagesize(0, MaxY - 13, MaxX, MaxY + 1);
        StatusImage = GetMemory(SaveStatusValue);
    }
    if (height || (StatusImage && StatusCovered)) {
        GetImage(0, MaxY - 13, MaxX, MaxY + 1, StatusImage);
    }
}
