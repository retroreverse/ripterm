/* Save choice. */

extern long ChooseValue;  /* Shared by Choose and SaveChoice */
extern int ChooseValue3;  /* Shared by Choose and SaveChoice */
extern long AllocHook;  /* Allocate hook shared across routines */
extern int far farfree();
extern int far imagesize();
extern int far putimage();
extern int far GetImage();

/* Save choice. Calls GetImage. */
void far SaveChoice(int value, char far *dest)
{
    int value2;  /* Result from imagesize */

    if (value >= 0) {
        value2 = imagesize((*(long far *)(dest + (value << 3))), (*(long far
            *)(dest + (value << 3) + 4)));
        if (!ChooseValue || value2 > ChooseValue3) {
            if (ChooseValue) {
                farfree(ChooseValue);
            }
            ChooseValue = 0L;
            ChooseValue3 = 0;
            if (!(ChooseValue = ((long (far *)())AllocHook)(value2))) {
                return;
            }
            ChooseValue3 = value2;
        }
        GetImage((*(long far *)(dest + (value << 3))), (*(long far *)(dest +
            (value << 3) + 4)), ChooseValue);
        putimage((*(long far *)(dest + (value << 3))), ChooseValue, 4);
    }
}
