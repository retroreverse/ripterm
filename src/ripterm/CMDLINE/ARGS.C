/* Read the command line and collect startup options. */

extern char LastCarrier;  /* Last carrier shared across routines */
extern char OnlineStart;  /* Online start shared across routines */
extern char TerminalFlag;  /* Terminal flag shared across routines */
extern char TitleEnabled;  /* Title enabled shared across routines */
extern char CmdlineFlag;  /* Shared by ParseArgs and InitTerminal */
extern char TermTxtRiptermPho[];  /* Display text for ParseArgs */
extern char CmdlineFlag2;  /* Cmdline flag 2 shared across routines */
extern char ConfigFile[];  /* Config file shared across routines */
extern int StartupEntry;  /* Shared by ParseArgs and Terminal */
extern char CmdlineTxtQuery[];  /* Display text for ParseArgs */
extern char CmdlineTxtHelp[];  /* Display text for ParseArgs */
extern char CmdlineTxtHelp2[];  /* Display text for ParseArgs */
extern char CmdlineTxtHelp3[];  /* Display text for ParseArgs */
extern char CmdlineTxtText[];  /* Display text for ParseArgs */
extern char CmdlineTxtCnf[];  /* Display text for ParseArgs */
extern char CmdlineTxtPho[];  /* Display text for ParseArgs */
extern int far strcpy(), stricmp(), strupr(), toupper();
extern unsigned far strlen();
extern long far atol();
extern char _ctype[];  /* Ctype shared across routines */
extern void far DefaultExt(), SetZoom(), ScriptName(), Usage();

/* Read the command line and collect startup options. Uses Usage and SetZoom. */
void far ParseArgs(int argc, char far * far *argv)
{
    int i, j;
    int done;  /* Done */

    for (i = 1; i < argc; i++) {
        done = 1;
        strupr(argv[i]);
        if (!stricmp(argv[i], CmdlineTxtQuery) ||
            !stricmp(argv[i], CmdlineTxtHelp) ||
            !stricmp(argv[i], CmdlineTxtHelp2) ||
            !stricmp(argv[i], CmdlineTxtHelp3))
            Usage(10);
        if (argv[i][0] == '-' || argv[i][0] == '/') {
            for (j = 1; strlen(argv[i]) > j; j++) {
                switch (toupper(argv[i][j])) {
                case 'E':
                    TerminalFlag = 1;
                    break;
                case 'M':
                    CmdlineFlag = 0;
                    break;
                case 'N':
                    TitleEnabled = 0;
                    break;
                case 'O':
                    OnlineStart = 1;
                    LastCarrier = 1;
                    break;
                case 'S':
                    if (!*(argv[i] + j + 1))
                        Usage(10);
                    strcpy(ConfigFile, argv[i] + j + 1);
                    strupr(ConfigFile);
                    CmdlineFlag2 = 1;
                    DefaultExt(ConfigFile, CmdlineTxtText, CmdlineTxtCnf);
                    done = 1;
                    break;
                case 'P':
                    if (!*(argv[i] + j + 1))
                        Usage(10);
                    strcpy(TermTxtRiptermPho, argv[i] + j + 1);
                    strupr(TermTxtRiptermPho);
                    DefaultExt(TermTxtRiptermPho, CmdlineTxtText,
                        CmdlineTxtPho);
                    done = 1;
                    break;
                case 'R':
                    if (!*(argv[i] + j + 1))
                        Usage(10);
                    ScriptName(argv[i] + j + 1);
                    done = 1;
                    break;
                case 'D':
                    if (!*(argv[i] + j + 1) || !(_ctype[*(argv[i] + j + 1) +
                        1] & 2))
                        Usage(10);
                    StartupEntry = atol(argv[i] + j + 1);
                    if (StartupEntry < 1 || StartupEntry > 100)
                        Usage(10);
                    TitleEnabled = 0;
                    done = 1;
                    break;
                case 'Z':
                    SetZoom(0);
                    break;
                default:
                    Usage(10);
                }
                if (done)
                    break;
            }
        }
    }
}
