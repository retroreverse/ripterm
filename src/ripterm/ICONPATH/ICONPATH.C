/* Icon path. */

extern char IconpathData[];
extern char IconpathFmtS[];
extern char IconpathTxtHlp[];
extern char IconpathTxtHl2[];
extern char IconpathFmtIconsS[];
extern char IconName[];
extern char SystemPath[];
extern int far sprintf();
extern long far FindNoCase();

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
