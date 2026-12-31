/* Dial defaults. */

extern char DialTime[];  /* Dial time shared across routines */
extern char DialTxt30[];  /* Display text for DialDefaults */
extern int DialSeconds;  /* Shared by Dial and DialDefaults */
extern int far atol();
extern int far strcpy();

/* Handle dial defaults. Calls atol and strcpy. */
void far DialDefaults(void)
{
    DialSeconds = atol(DialTime);
    if (DialSeconds < 0 || DialSeconds > 99) {
        DialSeconds = 30;
        strcpy(DialTime, DialTxt30);
    }
}
