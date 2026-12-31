/* Button command. */

int cdecl __abs__(int);
extern char far *Buttons;
extern char far *MessageBuf;
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern int far strncpy();

long far CheckDigits() { }
int far ReadBase36() { }
long far SelectGroup() { }
int far SaveButtonText() { }
int far JoinButtonText() { }
int far SendGroup() { }

void far ButtonCommand(char far *command, int flags)
{
    int value;
    char far *ptr;
    char temp;
    char buf[5];
    long offset;
    char buf2[1024];
    char buf3[72];

    setmem(buf3, 72, (char)0);
    while (command && (*(char far *)command) != 0) {
        if ((ptr = (char far *)CheckDigits(command))) {
            if ((*(unsigned int *)(char *)&ptr) > (*(unsigned int *)(char
                *)&command)) {
                temp = (*(char far *)ptr);
                (*(char far *)ptr) = 0;
                strcpy(buf2, command);
                SendGroup(buf2);
            } else {
                temp = 0;
                if ((ptr = (char far *)CheckDigits(command + 1))) {
                    temp = (*(char far *)ptr);
                    (*(char far *)ptr) = 0;
                }
                value = ReadBase36(command, buf3, buf);
                if (value < 0) {
                    if ((*(int far *)(Buttons + (flags * 72) + 57)) & 1) {
                        JoinButtonText((*(long *)buf), flags);
                    retry:;
                        goto check;
                    }
                    SaveButtonText((*(long *)buf), (__abs__(value)) - 1);
                    goto retry;
                }
                if (!value) {
                    if ((*(unsigned int *)buf) > (*(unsigned int *)(char
                        *)&command)) {
                        SendGroup((*(long *)buf));
                    } else {
                        SendGroup(command);
                    }
                } else {
                    offset = SelectGroup((*(long *)buf), value, buf3);
                    if (offset) {
                        strncpy(MessageBuf, offset, 4095);
                        (*(char far *)(MessageBuf + 4095)) = 0;
                        SendGroup(MessageBuf);
                    }
                }
            check:;
                if (!temp) {
                    break;
                }
            }
            (*(char far *)ptr) = temp;
            command = ptr;
        } else {
            SendGroup(command);
            break;
        }
    }
}
