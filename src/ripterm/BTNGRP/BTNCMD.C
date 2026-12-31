/* Button command. */

int cdecl __abs__(int);
extern char far *Buttons;  /* Buttons shared across routines */
extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern int far strncpy();

/* Local call target for BCC. The object joiner resolves CheckDigits in its own module. */
long far CheckDigits() { }
/* Local call target for BCC. The object joiner resolves ReadBase36 in its own module. */
int far ReadBase36() { }
/* Local call target for BCC. The object joiner resolves SelectGroup in its own module. */
long far SelectGroup() { }
/* Local call target for BCC. The object joiner resolves SaveButtonText in its own module. */
int far SaveButtonText() { }
/* Local call target for BCC. The object joiner resolves JoinButtonText in its own module. */
int far JoinButtonText() { }
/* Local call target for BCC. The object joiner resolves SendGroup in its own module. */
int far SendGroup() { }

/* Handle button command. Uses CheckDigits and SelectGroup. */
void far ButtonCommand(char far *command, int flags)
{
    int value;  /* Result from ReadBase36 */
    char far *ptr;  /* Result from CheckDigits */
    char temp;
    char buf[5];  /* Working buffer */
    long offset;  /* Result from SelectGroup */
    char buf2[1024];  /* Passed to strcpy */
    char buf3[72];  /* Passed to setmem */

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
