/* Dial defaults. */

extern char DialTime[];
extern char DialTxt30[];
extern int DialSeconds;
extern int far atol();
extern int far strcpy();

void far DialDefaults(void)
{
    DialSeconds = atol(DialTime);
    if (DialSeconds < 0 || DialSeconds > 99) {
        DialSeconds = 30;
        strcpy(DialTime, DialTxt30);
    }
}
