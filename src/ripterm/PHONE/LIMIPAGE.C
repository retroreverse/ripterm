/* Limit page. */

extern int FirstEntry;  /* First entry shared across routines */

/* Handle limit page. Called by PhonePgDn and PositionEntry. */
void far LimitPage(void)
{
    if (FirstEntry > 90) {
        FirstEntry = 90;
    }
}
