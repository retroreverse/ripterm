/* Save choice. */

extern long ChooseValue;
extern int ChooseValue3;
extern long AllocHook;
extern int far farfree();
extern int far imagesize();
extern int far putimage();
extern int far GetImage();

void far SaveChoice(int value, char far *dest)
{
    int value2;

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
