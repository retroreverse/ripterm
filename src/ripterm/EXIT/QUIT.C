/* Close the session and return the DOS exit code. */

extern char SavedLocks;  /* Shared by Quit and InitTerminal */
extern int far bioskey();
extern int far exit();
extern int far IrqPriority();
extern int far SetShift();
extern int far ClearShift();

/* Local call target for BCC. The object joiner resolves CloseTerminal in its own module. */
int far CloseTerminal() { }

/* Close down the program and return to DOS. */
void far Quit(int status)
{
    CloseTerminal();
    if (SavedLocks != 0) {
        SetShift(16);
    } else {
        ClearShift(16);
    }
    bioskey(1);
    IrqPriority(0);
    exit(status);
}
