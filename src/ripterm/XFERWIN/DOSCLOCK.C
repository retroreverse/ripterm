/* Combine DOS date and time into a single time value. */

extern int far dostounix();
extern int far getdate();
extern int far gettime();

/* Combine DOS date and time into a single time value. Uses getdate and dostounix. */
void far DosClock(void)
{
    char date[4];  /* Passed to getdate */
    char time[4];  /* Passed to gettime */

    getdate(date);
    gettime(time);
    dostounix(date, time);
}
