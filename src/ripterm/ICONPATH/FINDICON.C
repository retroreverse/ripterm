/* Find icon. */

extern char IconpathData[];  /* Shared by FindIcon and IconPath */
extern char IconpathFmtIconsS[];  /* Format template for FindIcon */
extern char IconName[];  /* Shared by FindIcon and IconPath */
extern char SystemPath[];  /* System path shared across routines */
extern int far access();
extern int far sprintf();
extern int far ApplyPen();

/* Find icon. Return IconName. */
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
