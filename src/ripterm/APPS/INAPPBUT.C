/* Init app buttons. */

extern char AppCtrl8[];  /* App ctrl 8 shared across routines */
extern char AppCtrl9;  /* App ctrl 9 shared across routines */
extern char AppCtrl10;  /* App ctrl 10 shared across routines */
extern char AppData3;  /* Shared by InitAppButtons and ReadAppButtons */
extern int AppMode;  /* App mode shared across routines */
extern char AppFlags;  /* App flags shared across routines */

/* Initialize app buttons. Called by EditApp. */
void far InitAppButtons(void)
{
    (*(char *)AppCtrl8) = 0;
    AppCtrl9 = 0;
    AppCtrl10 = 0;
    AppData3 = AppFlags;
    AppCtrl8[AppMode * 56] = 1;
}
