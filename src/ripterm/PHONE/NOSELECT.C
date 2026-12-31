/* Unsupported port selection request. */

extern char PhoneTxtYouMustSelectDirec[];
extern int far Message();

void far NoSelection(void)
{
    Message(-1, PhoneTxtYouMustSelectDirec);
}
