/* Close the session and return the DOS exit code. */

extern char SavedLocks;
extern int far bioskey();
extern int far exit();
extern int far IrqPriority();
extern int far SetShift();
extern int far ClearShift();

int far CloseTerminal() { }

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
