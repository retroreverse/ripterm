/* Reset margins. */

extern int WrapActive;  /* Shared by MeasureFace and ResetMargins */
extern int WrapLeft;  /* Wrap left shared across routines */
extern int WrapTop;  /* Shared by MeasureFace and ResetMargins */
extern int WrapRight;  /* Shared by MeasureFace and ResetMargins */
extern int WrapBottom;  /* Shared by MeasureFace and ResetMargins */

/* Reset margins. Called by RipCommand. */
void far ResetMargins(void)
{
    WrapActive = 0;
    WrapLeft = -1;
    WrapTop = -1;
    WrapRight = -1;
    WrapBottom = -1;
}
