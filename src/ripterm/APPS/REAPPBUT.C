/* Read app buttons. */

extern char AppCtrl8;
extern char AppCtrl9;
extern char AppCtrl10;
extern char AppData3;
extern int AppMode;
extern int AppFlags;

void far ReadAppButtons(void)
{
    if (AppCtrl8 != 0) {
        AppMode = 0;
    }
    if (AppCtrl9 != 0) {
        AppMode = 1;
    }
    if (AppCtrl10 != 0) {
        AppMode = 2;
    }
    if (AppData3 != 0) {
        AppFlags = 1;
    } else {
        AppFlags = 0;
    }
}
