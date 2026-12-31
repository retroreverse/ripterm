/* Link status. */

extern long ComPort;
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern char StatusTxtOnline[];
extern char StatusTxtOffline[];
extern char StatusTxtLoading[];
extern int MaxY;
extern int MaxX;
extern int far bar();
extern int far setfillstyle();
extern int far setviewport();
extern int far ColorText();
extern int far Carrier();

void far LinkStatus(void)
{
    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    setfillstyle(1, 7);
    bar(MaxX - 68, MaxY - 9, MaxX - 13, MaxY - 2);
    if (ComPort) {
        if (Carrier()) {
            ColorText(1, MaxX - 72, MaxY - 1, StatusTxtOnline);
            return;
        }
        ColorText(0, MaxX - 68, MaxY - 1, StatusTxtOffline);
        return;
    }
    ColorText(1, MaxX - 72, MaxY - 1, StatusTxtLoading);
}
