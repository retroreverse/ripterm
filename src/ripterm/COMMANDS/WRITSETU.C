/* Write setup. */

extern char CommandsTxtSetupInformationS[];
extern int far Message();
extern int far SaveConfig();

void far WriteSetup(void)
{
    if (SaveConfig()) {
        Message(307, CommandsTxtSetupInformationS);
    }
}
