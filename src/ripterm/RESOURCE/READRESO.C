/* Read resources. */

extern char ResourceBuf[];  /* Working buffer used by BindImages */
extern char ResourceBuf2[];  /* Working buffer used by BindImages */
extern char ResourceBuf3[];  /* Working buffer used by BindImages */
extern char ResourceBuf4[];  /* Working buffer used by BindImages */
extern char ResourceBuf5[];  /* Working buffer used by BindImages */
extern char ResourceBuf6[];  /* Working buffer used by BindImages */
extern char ResourceBuf7[];  /* Working buffer used by BindImages */
extern char ResourceBuf8[];  /* Working buffer used by BindImages */
extern char ResourceBuf9[];  /* Working buffer used by BindImages */
extern char ResourceBuf10[];  /* Working buffer used by BindImages */
extern char ResourceBuf11[];  /* Working buffer used by BindImages */
extern char ResourceBuf12[];  /* Working buffer used by BindImages */
extern char ResourceBuf13[];  /* Working buffer used by BindImages */
extern char ResourceBuf14[];  /* Working buffer used by BindImages */
extern char ResourceTxtStatUp[];  /* Display text for ReadResources */
extern char ResourceTxtStatDwn[];  /* Display text for ReadResources */
extern char ResourceTxtStatPgu[];  /* Display text for ReadResources */
extern char ResourceTxtStatPgd[];  /* Display text for ReadResources */
extern char ResourceTxtStatHom[];  /* Display text for ReadResources */
extern char ResourceTxtStatEnd[];  /* Display text for ReadResources */
extern char ResourceTxtStatExt[];  /* Display text for ReadResources */
extern char ResourceTxtStatPrt[];  /* Display text for ReadResources */
extern char ResourceTxtStatAgn[];  /* Display text for ReadResources */
extern char ResourceTxtStatSch[];  /* Display text for ReadResources */
extern char ResourceTxtStatWrt[];  /* Display text for ReadResources */
extern char ResourceTxtStatSav[];  /* Display text for ReadResources */
extern char ResourceTxtStatHlp[];  /* Display text for ReadResources */
extern char ResourceTxtStatScl[];  /* Display text for ReadResources */
extern char ResourceTxtRiptermRes[];  /* Display text for ReadResources */
extern char ResourceFmtCannotOpenFileS[];  /* Format template for ReadResources */
extern char ResourceTxtResources[];  /* Display text for ReadResources */
extern int far close();
extern int far open();
extern int far Message();
extern int far LowMemory();

/* Local call target for BCC. The object joiner resolves LoadResource in its own module. */
long far LoadResource() { }
/* Local call target for BCC. The object joiner resolves BindImages in its own module. */
int far BindImages() { }
/* Local call target for BCC. The object joiner resolves FreeImages in its own module. */
int far FreeImages() { }

/* Read resources. Uses Message and FreeImages. */
int far ReadResources(void)
{
    int value;  /* Result from open */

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
