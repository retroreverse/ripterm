/* Open listing. */

extern char PhoneioData[];  /* Phoneio data shared across routines */
extern char PhoneioTxtW[];  /* Display text for OpenListing */
extern char PhoneioFmtCannotOpenSOutput[];  /* Format template for OpenListing */
extern long ListingFile;  /* Listing file shared across routines */
extern long far fopen();
extern int far CheckPath();
extern int far Message();
extern int far Overwrite();

/* Open listing. Uses CheckPath and Overwrite. */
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
