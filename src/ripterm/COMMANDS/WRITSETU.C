/* Write setup. */

extern char CommandsTxtSetupInformationS[];  /* Display text for WriteSetup */
extern int far Message();
extern int far SaveConfig();

/* Write setup. Calls SaveConfig and Message. */
void far WriteSetup(void)
{
    if (SaveConfig()) {
        Message(307, CommandsTxtSetupInformationS);
    }
}
