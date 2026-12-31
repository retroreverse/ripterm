/* Unsupported port directory request. */

extern char PhoneTxtPhoneDirectoryNotO[];  /* Display text for NoDirectory */
extern int far Message();

/* Handle no directory. Calls Message. */
void far NoDirectory(void)
{
    Message(-1, PhoneTxtPhoneDirectoryNotO);
}
