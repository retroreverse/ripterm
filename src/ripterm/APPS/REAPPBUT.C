/* Read app buttons. */

extern char AppCtrl8;  /* App ctrl 8 shared across routines */
extern char AppCtrl9;  /* App ctrl 9 shared across routines */
extern char AppCtrl10;  /* App ctrl 10 shared across routines */
extern char AppData3;  /* Shared by InitAppButtons and ReadAppButtons */
extern int AppMode;  /* App mode shared across routines */
extern int AppFlags;  /* App flags shared across routines */

/* Read app buttons. Called by EditApp. */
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
