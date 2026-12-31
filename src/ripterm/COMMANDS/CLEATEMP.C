/* Clean temp. */

extern char CommandsTxtRiptermSav[];
extern char CommandsTxtRipfieldSav[];
extern char CommandsTxtScrapbufSav[];
extern char CommandsTxtRipclipBrd[];

int far RemoveFiles() { }

void far CleanTemp(void)
{
    RemoveFiles(CommandsTxtRiptermSav);
    RemoveFiles(CommandsTxtRipfieldSav);
    RemoveFiles(CommandsTxtScrapbufSav);
    RemoveFiles(CommandsTxtRipclipBrd);
}
