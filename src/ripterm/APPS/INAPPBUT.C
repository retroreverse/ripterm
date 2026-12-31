/* Init app buttons. */

extern char AppCtrl8[];
extern char AppCtrl9;
extern char AppCtrl10;
extern char AppData3;
extern int AppMode;
extern char AppFlags;

void far InitAppButtons(void)
{
    (*(char *)AppCtrl8) = 0;
    AppCtrl9 = 0;
    AppCtrl10 = 0;
    AppData3 = AppFlags;
    AppCtrl8[AppMode * 56] = 1;
}
