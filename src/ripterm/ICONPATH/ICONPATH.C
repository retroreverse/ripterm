/* Icon path. */

extern char IconpathData[];  /* Shared by FindIcon and IconPath */
extern char IconpathFmtS[];  /* Format template for IconPath */
extern char IconpathTxtHlp[];  /* Display text for IconPath */
extern char IconpathTxtHl2[];  /* Display text for IconPath */
extern char IconpathFmtIconsS[];  /* Format template for FindIcon */
extern char IconName[];  /* Shared by FindIcon and IconPath */
extern char SystemPath[];  /* System path shared across routines */
extern int far sprintf();
extern long far FindNoCase();

/* Icon path. Return IconName. */
long far IconPath(long data)
{
    if ((*(char *)SystemPath) != 0) {
        sprintf(IconName, IconpathData, SystemPath, data);
    } else {
        if (FindNoCase(data, IconpathTxtHlp) || FindNoCase(data,
            IconpathTxtHl2)) {
            sprintf(IconName, IconpathFmtS, data);
        } else {
            sprintf(IconName, IconpathFmtIconsS, data);
        }
    }
    return IconName;
}
