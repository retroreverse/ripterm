/* Find icon. */

extern char IconpathData[];
extern char IconpathFmtIconsS[];
extern char IconName[];
extern char SystemPath[];
extern int far access();
extern int far sprintf();
extern int far ApplyPen();

long far FindIcon(long data)
{
    if ((*(char *)SystemPath) != 0) {
        sprintf(IconName, IconpathData, SystemPath, data);
        if (!(access(IconName, 0))) {
            goto doApplyPen;
        }
    }
    sprintf(IconName, IconpathFmtIconsS, data);
doApplyPen:;
    ApplyPen();
    return IconName;
}
