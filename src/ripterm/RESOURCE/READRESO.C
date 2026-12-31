/* Read resources. */

extern char ResourceBuf[];
extern char ResourceBuf2[];
extern char ResourceBuf3[];
extern char ResourceBuf4[];
extern char ResourceBuf5[];
extern char ResourceBuf6[];
extern char ResourceBuf7[];
extern char ResourceBuf8[];
extern char ResourceBuf9[];
extern char ResourceBuf10[];
extern char ResourceBuf11[];
extern char ResourceBuf12[];
extern char ResourceBuf13[];
extern char ResourceBuf14[];
extern char ResourceTxtStatUp[];
extern char ResourceTxtStatDwn[];
extern char ResourceTxtStatPgu[];
extern char ResourceTxtStatPgd[];
extern char ResourceTxtStatHom[];
extern char ResourceTxtStatEnd[];
extern char ResourceTxtStatExt[];
extern char ResourceTxtStatPrt[];
extern char ResourceTxtStatAgn[];
extern char ResourceTxtStatSch[];
extern char ResourceTxtStatWrt[];
extern char ResourceTxtStatSav[];
extern char ResourceTxtStatHlp[];
extern char ResourceTxtStatScl[];
extern char ResourceTxtRiptermRes[];
extern char ResourceFmtCannotOpenFileS[];
extern char ResourceTxtResources[];
extern int far close();
extern int far open();
extern int far Message();
extern int far LowMemory();

long far LoadResource() { }
int far BindImages() { }
int far FreeImages() { }

int far ReadResources(void)
{
    int value;

    if ((value = open(ResourceTxtRiptermRes, -32767)) == (-1)) {
        Message(-1, ResourceFmtCannotOpenFileS, ResourceTxtRiptermRes);
    } else {
        if (LoadResource(value, ResourceTxtStatUp, ResourceBuf) &&
            LoadResource(value, ResourceTxtStatDwn, ResourceBuf2) &&
            LoadResource(value, ResourceTxtStatPgu, ResourceBuf3) &&
            LoadResource(value, ResourceTxtStatPgd, ResourceBuf4) &&
            LoadResource(value, ResourceTxtStatHom, ResourceBuf5) &&
            LoadResource(value, ResourceTxtStatEnd, ResourceBuf6) &&
            LoadResource(value, ResourceTxtStatExt, ResourceBuf7) &&
            LoadResource(value, ResourceTxtStatPrt, ResourceBuf8) &&
            LoadResource(value, ResourceTxtStatAgn, ResourceBuf9) &&
            LoadResource(value, ResourceTxtStatSch, ResourceBuf10) &&
            LoadResource(value, ResourceTxtStatWrt, ResourceBuf11) &&
            LoadResource(value, ResourceTxtStatSav, ResourceBuf12) &&
            LoadResource(value, ResourceTxtStatHlp, ResourceBuf13) &&
            LoadResource(value, ResourceTxtStatScl, ResourceBuf14)) {
            close(value);
            BindImages();
            return 1;
        }
        close(value);
        LowMemory(0L, ResourceTxtResources);
        FreeImages();
    }
    return 0;
}
