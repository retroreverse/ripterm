/* Phone help. */

extern int far ShowHelp();

/* Handle phone help. Calls ShowHelp. */
void far PhoneHelp(long window)
{
    if (window) ;
    ShowHelp(520);
}
