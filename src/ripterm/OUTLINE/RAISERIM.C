/* Raised outline. */

extern int far DrawRim();

/* Handle raised rim. Calls DrawRim. */
void far RaisedRim(long start, long corner)
{
    DrawRim(start, corner, 15, 8);
}
