/* Ask value. */

extern char DataSecurity;  /* Data security shared across routines */
extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern char VarFlag5[];  /* Variable flag 5 shared across routines */
extern char VarTxtPleaseEnter[];  /* Display text for AskValue */
extern char VarTxtQuery[];  /* Display text for AskValue */
extern char VarTxtPleaseEnterValue[];  /* Display text for AskValue */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */
extern int far setmem(char far *, int, char);
extern int far sprintf();
extern int far strcat();
extern int far strcpy();
extern int far strlen();
extern int far strncpy();
extern long far Format();
extern int far Message();
extern int far Prompt();

/* Local call target for BCC. The object joiner resolves SplitField in its own module. */
int far SplitField() { }
/* Local call target for BCC. The object joiner resolves LimitText in its own module. */
int far LimitText() { }
/* Local call target for BCC. The object joiner resolves ExpandHost in its own module. */
int far ExpandHost() { }
/* Local call target for BCC. The object joiner resolves SetVar in its own module. */
int far SetVar() { }
/* Local call target for BCC. The object joiner resolves StoreVar in its own module. */
int far StoreVar() { }

/* Ask value. Uses Format and StoreVar. */
int far AskValue(char far *field, char far *name, int width, char far *value)
{
    long offset;  /* Result from Format */
    char far *ptr;  /* Local copy of VarFlag5 */
    char far *ptr2;  /* Passed to LimitText */
    char buf[62];  /* Passed to setmem */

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
