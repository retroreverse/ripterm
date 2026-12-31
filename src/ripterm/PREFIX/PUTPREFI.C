/* Put prefixes. */

extern char PrefixA[];  /* Prefix a shared across routines */
extern char PrefixB[];  /* Prefix b shared across routines */
extern char PrefixC[];  /* Prefix c shared across routines */
extern char SuffixA[];  /* Suffix a shared across routines */
extern char SuffixB[];  /* Suffix b shared across routines */
extern char SuffixC[];  /* Suffix c shared across routines */
extern char DialPrefix;  /* Dial prefix shared across routines */
extern char DialSuffix;  /* Dial suffix shared across routines */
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

/* Put prefixes. Calls strcpy. */
void far PutPrefixes(void)
{
    strcpy(PrefixA, PrefixLabel15);
    strcpy(PrefixB, PrefixLabel14);
    strcpy(PrefixC, PrefixLabel13);
    strcpy(SuffixA, PrefixLabel12);
    strcpy(SuffixB, PrefixLabel11);
    strcpy(SuffixC, PrefixLabel10);
    if (PrefixCtrl6 != 0) {
        DialPrefix = 0;
    }
    if (PrefixCtrl7 != 0) {
        DialPrefix = 1;
    }
    if (PrefixCtrl8 != 0) {
        DialPrefix = 2;
    }
    if (PrefixCtrl11 != 0) {
        DialSuffix = 0;
    }
    if (PrefixCtrl12 != 0) {
        DialSuffix = 1;
    }
    if (PrefixData != 0) {
        DialSuffix = 2;
    }
}
