/* Open apps. */

extern char AppTxtRiptermApp[];  /* Display text for CreateApps */
extern int far open();

/* Local call target for BCC. The object joiner resolves CreateApps in its own module. */
int far CreateApps() { }

/* Open apps. Calls CreateApps. */
int far OpenApps(void)
{
    int result;  /* Result from open */

    if ((result = open(AppTxtRiptermApp, -32764, 384)) == (-1)) {
        if (!(CreateApps())) {
            return -1;
        }
        return open(AppTxtRiptermApp, -32764, 384);
    }
    return result;
}
