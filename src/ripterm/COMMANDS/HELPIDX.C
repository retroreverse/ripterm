/* Help index. */

extern int far ShowHelp();

/* Handle help index. Calls ShowHelp. */
void far HelpIndex(void)
{
    ShowHelp(1);
}
