/* Usage. */

extern char CmdlineTxtLf[];
extern char CmdlineTxtFormatRiptermEmnoz[];
extern char CmdlineTxtEDisablesExtendedK[];
extern char CmdlineTxtMDisablesAllMouseA[];
extern char CmdlineTxtNParameterSuppress[];
extern char CmdlineTxtOIndicatesYouAreAl[];
extern char CmdlineTxtZDisablesZoomingWi[];
extern char CmdlineTxtDEntryDialEntryUpo[];
extern char CmdlineTxtPFileUsesAnAlterna[];
extern char CmdlineTxtRFilePlayBackRipFi[];
extern char CmdlineTxtSFileUsesAnAlterna[];
extern char _streams[];
extern int far clrscr();
extern int far exit();
extern int far fprintf();

int far Banner() { }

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
