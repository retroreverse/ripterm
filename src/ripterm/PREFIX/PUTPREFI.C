/* Put prefixes. */

extern char PrefixA[];
extern char PrefixB[];
extern char PrefixC[];
extern char SuffixA[];
extern char SuffixB[];
extern char SuffixC[];
extern char DialPrefix;
extern char DialSuffix;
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
