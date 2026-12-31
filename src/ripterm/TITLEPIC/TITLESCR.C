/* Use the built-in panel if the PCX file is missing. */

extern char TitlepicTxtRiptermPcx[];
extern int far access();
extern int far PcxTitle();

int far TitlePanel() { }

void far TitleScreen(void)
{
    if (access(TitlepicTxtRiptermPcx, 0) || !(PcxTitle())) {
        TitlePanel();
    }
}
