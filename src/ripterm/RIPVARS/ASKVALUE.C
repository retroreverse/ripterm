/* Ask value. */

extern char DataSecurity;
extern char far *MessageBuf;
extern char VarFlag5[];
extern char VarTxtPleaseEnter[];
extern char VarTxtQuery[];
extern char VarTxtPleaseEnterValue[];
extern char far *WorkBuf;
extern int far setmem(char far *, int, char);
extern int far sprintf();
extern int far strcat();
extern int far strcpy();
extern int far strlen();
extern int far strncpy();
extern long far Format();
extern int far Message();
extern int far Prompt();

int far SplitField() { }
int far LimitText() { }
int far ExpandHost() { }
int far SetVar() { }
int far StoreVar() { }

int far AskValue(char far *field, char far *name, int width, char far *value)
{
    long offset;
    char far *ptr;
    char far *ptr2;
    char buf[62];

    if (!name || !(*(signed char far *)name)) {
        return 0;
    }
    if (width <= 0 || width > 60) {
        width = 60;
    }
    ptr = VarFlag5;
    offset = Format(VarTxtPleaseEnter, name);
    if (!value || !(*(signed char far *)value)) {
        return 0;
    }
    SplitField(value, (char far *)&offset, (char far *)&ptr);
    ptr2 = WorkBuf + 25000;
    ExpandHost(offset, MessageBuf, 60);
    ExpandHost(ptr, ptr2, width);
    LimitText(MessageBuf, 60);
    LimitText(ptr2, width);
    for (;;) {
        if (!(*(signed char far *)ptr2) || DataSecurity != 0 || !((*(int far
            *)field) & 4)) {
            setmem(buf, 61, (char)0);
            strncpy(buf, ptr2, 60);
            if (!(*(signed char far *)MessageBuf)) {
                sprintf(MessageBuf, VarTxtPleaseEnter, name);
            } else {
                strcat(MessageBuf, VarTxtQuery);
            }
            if (!(Prompt(20, 20, buf, width, MessageBuf, -1))) {
                return 0;
            }
            strcpy(ptr2, buf);
        }
        if (strlen(ptr2) || !((*(int far *)field) & 2)) {
            break;
        }
        Message(-1, VarTxtPleaseEnterValue);
        (*(char far *)ptr2) = 0;
    }
    if (!((*(int far *)field) & 1)) {
        SetVar(name, ptr2);
    } else {
        StoreVar(name, ptr2);
    }
}
