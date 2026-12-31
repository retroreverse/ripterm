/* Open apps. */

extern char AppTxtRiptermApp[];
extern int far open();

int far CreateApps() { }

int far OpenApps(void)
{
    int result;

    if ((result = open(AppTxtRiptermApp, -32764, 384)) == (-1)) {
        if (!(CreateApps())) {
            return -1;
        }
        return open(AppTxtRiptermApp, -32764, 384);
    }
    return result;
}
