/* Usage. */

extern char CmdlineTxtLf[];  /* Display text for Usage */
extern char CmdlineTxtFormatRiptermEmnoz[];  /* Display text for Usage */
extern char CmdlineTxtEDisablesExtendedK[];  /* Display text for Usage */
extern char CmdlineTxtMDisablesAllMouseA[];  /* Display text for Usage */
extern char CmdlineTxtNParameterSuppress[];  /* Display text for Usage */
extern char CmdlineTxtOIndicatesYouAreAl[];  /* Display text for Usage */
extern char CmdlineTxtZDisablesZoomingWi[];  /* Display text for Usage */
extern char CmdlineTxtDEntryDialEntryUpo[];  /* Display text for Usage */
extern char CmdlineTxtPFileUsesAnAlterna[];  /* Display text for Usage */
extern char CmdlineTxtRFilePlayBackRipFi[];  /* Display text for Usage */
extern char CmdlineTxtSFileUsesAnAlterna[];  /* Display text for Usage */
extern char _streams[];  /* Streams shared across routines */
extern int far clrscr();
extern int far exit();
extern int far fprintf();

/* Local call target for BCC. The object joiner resolves Banner in its own module. */
int far Banner() { }

/* Print the command-line syntax. */
void far Usage(int value)
{
    clrscr();
    Banner();
    fprintf((_streams + 40), CmdlineTxtLf);
    fprintf((_streams + 40), CmdlineTxtFormatRiptermEmnoz);
    fprintf((_streams + 40), CmdlineTxtEDisablesExtendedK);
    fprintf((_streams + 40), CmdlineTxtMDisablesAllMouseA);
    fprintf((_streams + 40), CmdlineTxtNParameterSuppress);
    fprintf((_streams + 40), CmdlineTxtOIndicatesYouAreAl);
    fprintf((_streams + 40), CmdlineTxtZDisablesZoomingWi);
    fprintf((_streams + 40), CmdlineTxtDEntryDialEntryUpo);
    fprintf((_streams + 40), CmdlineTxtPFileUsesAnAlterna);
    fprintf((_streams + 40), CmdlineTxtRFilePlayBackRipFi);
    fprintf((_streams + 40), CmdlineTxtSFileUsesAnAlterna);
    exit(value);
}
