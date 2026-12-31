/* Link status. */

extern long ComPort;  /* Com port shared across routines */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern char StatusTxtOnline[];  /* Display text for LinkStatus */
extern char StatusTxtOffline[];  /* Display text for LinkStatus */
extern char StatusTxtLoading[];  /* Display text for LinkStatus */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far setfillstyle();
extern int far setviewport();
extern int far ColorText();
extern int far Carrier();

/* Link status. Calls Carrier and ColorText. */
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
