/* Recessed outline. */

extern int far DrawRim();

void far SunkenRim(long start, long corner)
{
    DrawRim(start, corner, 8, 15);
}
