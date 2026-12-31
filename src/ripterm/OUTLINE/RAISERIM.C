/* Raised outline. */

extern int far DrawRim();

void far RaisedRim(long start, long corner)
{
    DrawRim(start, corner, 15, 8);
}
