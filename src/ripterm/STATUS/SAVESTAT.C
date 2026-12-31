/* Keep the covered strip for use when the bar closes. */

extern int StatusCovered;
extern long StatusImage;
extern int SaveStatusValue;
extern int MaxY;
extern int MaxX;
extern int far imagesize();
extern long far GetMemory();
extern int far GetImage();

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
