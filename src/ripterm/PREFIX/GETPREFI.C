/* Get prefixes. */

extern char PrefixA[];
extern char PrefixB[];
extern char PrefixC[];
extern char SuffixA[];
extern char SuffixB[];
extern char SuffixC[];
extern char DialPrefix;
extern char DialSuffix;
extern char PrefixCtrl[];
extern char PrefixCtrl6;
extern char PrefixCtrl7;
extern char PrefixCtrl8;
extern char PrefixCtrl11;
extern char PrefixCtrl12;
extern char PrefixData;
extern char PrefixLabel10[];
extern char PrefixLabel11[];
extern char PrefixLabel12[];
extern char PrefixLabel13[];
extern char PrefixLabel14[];
extern char PrefixLabel15[];
extern int far strcpy();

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
