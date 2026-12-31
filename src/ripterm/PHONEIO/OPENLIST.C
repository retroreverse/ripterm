/* Open listing. */

extern char PhoneioData[];
extern char PhoneioTxtW[];
extern char PhoneioFmtCannotOpenSOutput[];
extern long ListingFile;
extern long far fopen();
extern int far CheckPath();
extern int far Message();
extern int far Overwrite();

int far OpenListing(long path)
{
    if (CheckPath(path)) {
        Message(-1, PhoneioData);
        return 0;
    }
    if (!(Overwrite(path))) {
        return 0;
    }
    if (!(ListingFile = fopen(path, PhoneioTxtW))) {
        Message(-1, PhoneioFmtCannotOpenSOutput, path);
        return 0;
    }
    return 1;
}
