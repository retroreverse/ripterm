/* Get prefixes. */

extern char PrefixA[];  /* Prefix a shared across routines */
extern char PrefixB[];  /* Prefix b shared across routines */
extern char PrefixC[];  /* Prefix c shared across routines */
extern char SuffixA[];  /* Suffix a shared across routines */
extern char SuffixB[];  /* Suffix b shared across routines */
extern char SuffixC[];  /* Suffix c shared across routines */
extern char DialPrefix;  /* Dial prefix shared across routines */
extern char DialSuffix;  /* Dial suffix shared across routines */
extern char PrefixCtrl[];  /* Shared by EditPrefixes and GetPrefixes */
extern char PrefixCtrl6;  /* Prefix ctrl 6 shared across routines */
extern char PrefixCtrl7;  /* Prefix ctrl 7 shared across routines */
extern char PrefixCtrl8;  /* Prefix ctrl 8 shared across routines */
extern char PrefixCtrl11;  /* Prefix ctrl 11 shared across routines */
extern char PrefixCtrl12;  /* Prefix ctrl 12 shared across routines */
extern char PrefixData;  /* Prefix data shared across routines */
extern char PrefixLabel10[];  /* Shared by GetPrefixes and PutPrefixes */
extern char PrefixLabel11[];  /* Shared by GetPrefixes and PutPrefixes */
extern char PrefixLabel12[];  /* Shared by GetPrefixes and PutPrefixes */
extern char PrefixLabel13[];  /* Shared by GetPrefixes and PutPrefixes */
extern char PrefixLabel14[];  /* Shared by GetPrefixes and PutPrefixes */
extern char PrefixLabel15[];  /* Shared by GetPrefixes and PutPrefixes */
extern int far strcpy();

/* Get prefixes. Calls strcpy. */
void far GetPrefixes(void)
{
    int i;

    strcpy(PrefixLabel15, PrefixA);
    strcpy(PrefixLabel14, PrefixB);
    strcpy(PrefixLabel13, PrefixC);
    strcpy(PrefixLabel12, SuffixA);
    strcpy(PrefixLabel11, SuffixB);
    strcpy(PrefixLabel10, SuffixC);
    i = 0;
    do {
        PrefixCtrl[i * 56] = 0;
        i++;
    } while (i < 15);
    if (DialPrefix == 0) {
        PrefixCtrl6 = 1;
    }
    if (DialPrefix == 1) {
        PrefixCtrl7 = 1;
    }
    if (DialPrefix == 2) {
        PrefixCtrl8 = 1;
    }
    if (DialSuffix == 0) {
        PrefixCtrl11 = 1;
    }
    if (DialSuffix == 1) {
        PrefixCtrl12 = 1;
    }
    if (DialSuffix == 2) {
        PrefixData = 1;
    }
}
