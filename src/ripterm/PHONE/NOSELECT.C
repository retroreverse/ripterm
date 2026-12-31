/* Unsupported port selection request. */

extern char PhoneTxtYouMustSelectDirec[];  /* Display text for NoSelection */
extern int far Message();

/* Handle no selection. Calls Message. */
void far NoSelection(void)
{
    Message(-1, PhoneTxtYouMustSelectDirec);
}
