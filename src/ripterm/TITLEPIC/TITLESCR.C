/* Use the built-in panel if the PCX file is missing. */

extern char TitlepicTxtRiptermPcx[];  /* Display text for TitleScreen */
extern int far access();
extern int far PcxTitle();

/* Local call target for BCC. The object joiner resolves TitlePanel in its own module. */
int far TitlePanel() { }

/* Use the built-in panel if the PCX file is missing. Calls PcxTitle and TitlePanel. */
void far TitleScreen(void)
{
    if (access(TitlepicTxtRiptermPcx, 0) || !(PcxTitle())) {
        TitlePanel();
    }
}
