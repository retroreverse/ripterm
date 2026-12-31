/* Set up the terminal and run until the caller quits. */

extern int far Terminal();
extern int far ParseArgs();
extern int far InitTerminal();
extern int far Quit();

/* Start the terminal and enter its command loop. */
int far main(int argc, long argv)
{
    ParseArgs(argc, argv);
    InitTerminal(argc, argv);
    Terminal();
    Quit(0);
    return 0;
}
