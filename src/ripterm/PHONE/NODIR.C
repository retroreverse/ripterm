/* Unsupported port directory request. */

extern char PhoneTxtPhoneDirectoryNotO[];
extern int far Message();

void far NoDirectory(void)
{
    Message(-1, PhoneTxtPhoneDirectoryNotO);
}
