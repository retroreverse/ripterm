/* Flush a file, apply its saved timestamp, and close it. */

#include <stdio.h>
#include <dos.h>

typedef struct {
    char head[20];  /* Queue head */
    long stamp;  /* Stamp */
    char mid[12];  /* Mid */
    FILE far *fp;  /* Open stream */
} StampedFile;

/* Local call target for BCC. The object joiner resolves SplitDate in its own module. */
void far SplitDate() {}

/* Flush a file, apply its saved timestamp, and close it. Calls SplitDate. */
void far CloseStamped(StampedFile far *sf)
{
    int year, month, day, sec;  /* Year, Month, Day, Seconds */
    long days, rem;  /* Days, Rem */
    union REGS regs;  /* Regs */
    int hour, minute;  /* Hour, Minute */

    if (sf->fp == NULL)
        return;
    fflush(sf->fp);
    if (sf->stamp != -1L) {
        days = sf->stamp / 86400L;
        rem = sf->stamp % 86400L;
        SplitDate(days + 2440588L, &year, &month, &day);
        hour = (int)(rem / 3600L);
        rem -= 3600L * hour;
        minute = (int)(rem / 60L);
        sec = (int)rem - minute * 60;
        regs.x.ax = 0x5701;
        regs.x.bx = fileno(sf->fp);
        regs.x.cx = sec / 2;
        regs.x.cx |= minute << 5;
        regs.x.cx |= hour << 11;
        regs.x.dx = day;
        regs.x.dx |= month << 5;
        regs.x.dx |= (year - 1980) << 9;
        int86(0x21, &regs, &regs);
    }
    fclose(sf->fp);
    sf->fp = NULL;
}
