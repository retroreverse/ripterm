/* Clean temp. */

extern char CommandsTxtRiptermSav[];  /* Display text for CleanTemp */
extern char CommandsTxtRipfieldSav[];  /* Display text for CleanTemp */
extern char CommandsTxtScrapbufSav[];  /* Display text for CleanTemp */
extern char CommandsTxtRipclipBrd[];  /* Display text for CleanTemp */

/* Local call target for BCC. The object joiner resolves RemoveFiles in its own module. */
int far RemoveFiles() { }

/* Clean temp. Calls RemoveFiles. */
void far CleanTemp(void)
{
    RemoveFiles(CommandsTxtRiptermSav);
    RemoveFiles(CommandsTxtRipfieldSav);
    RemoveFiles(CommandsTxtScrapbufSav);
    RemoveFiles(CommandsTxtRipclipBrd);
}
