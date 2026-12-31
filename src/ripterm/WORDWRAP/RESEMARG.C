/* Reset margins. */

extern int WrapActive;
extern int WrapLeft;
extern int WrapTop;
extern int WrapRight;
extern int WrapBottom;

void far ResetMargins(void)
{
    WrapActive = 0;
    WrapLeft = -1;
    WrapTop = -1;
    WrapRight = -1;
    WrapBottom = -1;
}
