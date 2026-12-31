/* Combine DOS date and time into a single time value. */

extern int far dostounix();
extern int far getdate();
extern int far gettime();

void far DosClock(void)
{
    char date[4];
    char time[4];

    getdate(date);
    gettime(time);
    dostounix(date, time);
}
