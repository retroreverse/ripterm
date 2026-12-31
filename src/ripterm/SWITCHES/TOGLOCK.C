/* Toggle lock. */

extern char far *Setup;  /* Setup shared across routines */
extern char HotKeysOff;  /* Hot keys off shared across routines */
extern int far bioskey();
extern int far SetShift();
extern int far ClearShift();

/* Toggle lock. Calls ClearShift and SetShift. */
void far ToggleLock(void)
{
    if ((*(int far *)(Setup + 20))) {
        ClearShift(16);
        (*(int far *)(Setup + 20)) = 0;
    } else {
        SetShift(16);
        (*(int far *)(Setup + 20)) = 1;
    }
    HotKeysOff = (char)(!(*(int far *)(Setup + 20)));
    bioskey(1);
}
