/* Expand button group selections into a command buffer. */

extern char far *MessageBuf;
extern char BtngrpTxtChooseOneHilighted[];
extern char far *WorkBuf;
extern char far *ButtonText[];

int far ParseVar(char far *src, char far **name);
char far * far ExpandVar(char far *name);
void far ShowMouse(void);
void far HideMouse(void);
void far movmem(void far *src, void far *dst, unsigned int len);
void far Message(int help, char far *text);
char far * far strcpy(char far *dst, const char far *src);
unsigned int far strlen(const char far *s);
char far * far strncpy(char far *dst, const char far *src, unsigned int n);

int far IsDigit36(char ch) {}
int far Digit36(char ch) {}
int far GroupButton(int group) {}
void far InvertGroup(int group) {}
void far InvertButton(int group) {}

char far * far SelectGroup(char far *text, int count, int far *groups)
{
    int textLen;
    int varLen;
    char far *msgPtr;
    char far *src;
    char far *dst;
    char far *token;
    char far *val;
    char far *btnVal;
    char far *outBuf;
    register int idx;
    int group;

    outBuf = WorkBuf + 20000;
    strlen(text);
    (void)textLen;
    MessageBuf[0xfff] = 0;
    strncpy(MessageBuf, text, 0xfff);
    for (idx = 0; idx < count; idx++) {
        group = groups[idx];
        if (ButtonText[group] == 0) {
            if (GroupButton(group)) {
                HideMouse();
                InvertGroup(-1);
                InvertButton(group);
                ShowMouse();
                Message(0x175, BtngrpTxtChooseOneHilighted);
                return 0;
            }
            continue;
        }
        msgPtr = MessageBuf;
        src = ButtonText[group];
        dst = outBuf;
        while (src != 0 && *src != 0) {
            if (*src == '$') {
                if (src[1] == '?' && src[2] == '$') {
                    while (msgPtr != 0 && *msgPtr != 0) {
                        *dst = *msgPtr;
                        msgPtr++;
                        dst++;
                    }
                    msgPtr = MessageBuf;
                    src += 3;
                } else if (src[1] == '?' && IsDigit36(src[2]) &&
                           src[3] == '$') {
                    group = Digit36(src[2]);
                    if (ButtonText[group] == 0) {
                        if (GroupButton(group)) {
                            HideMouse();
                            InvertGroup(-1);
                            InvertButton(group);
                            ShowMouse();
                            Message(0x175, BtngrpTxtChooseOneHilighted);
                            return 0;
                        }
                        src += 4;
                    } else {
                        btnVal = ButtonText[group];
                        while (*btnVal != 0) {
                            *dst = *btnVal;
                            btnVal++;
                            dst++;
                        }
                        src += 4;
                    }
                } else if (ParseVar(src, &token)) {
                    val = ExpandVar(token);
                    varLen = strlen(token);
                    if (val == 0) {
                        *dst++ = '$';
                        while (*token != 0) {
                            *dst++ = *token++;
                        }
                        *dst++ = '$';
                    } else {
                        while (*val != 0) {
                            *dst = *val;
                            val++;
                            dst++;
                        }
                    }
                    src += varLen + 2;
                }
            } else {
                *dst = *src;
                src++;
                dst++;
            }
            *dst = 0;
        }
        if (idx < count - 1) {
            if (strlen(outBuf) > 0xfff) {
                movmem(outBuf, MessageBuf, 0xfff);
                MessageBuf[0xfff] = 0;
            } else {
                strcpy(MessageBuf, outBuf);
            }
        }
    }
    return outBuf;
}
