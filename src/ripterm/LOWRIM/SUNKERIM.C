/* Recessed outline. */

extern int far DrawRim();

/* Handle sunken rim. Calls DrawRim. */
void far SunkenRim(long start, long corner)
{
    DrawRim(start, corner, 8, 15);
}
