/* Expand button group selections into a command buffer. */

extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern char BtngrpTxtChooseOneHilighted[];  /* Display text for SelectGroup */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */
extern char far *ButtonText[];  /* Button text shared across routines */

int far ParseVar(char far *src, char far **name);
char far * far ExpandVar(char far *name);
void far ShowMouse(void);
void far HideMouse(void);
void far movmem(void far *src, void far *dst, unsigned int len);
void far Message(int help, char far *text);
char far * far strcpy(char far *dst, const char far *src);
unsigned int far strlen(const char far *s);
char far * far strncpy(char far *dst, const char far *src, unsigned int n);

/* Local call target for BCC. The object joiner resolves IsDigit36 in its own module. */
int far IsDigit36(char ch) {}
/* Local call target for BCC. The object joiner resolves Digit36 in its own module. */
int far Digit36(char ch) {}
/* Local call target for BCC. The object joiner resolves GroupButton in its own module. */
int far GroupButton(int group) {}
/* Local call target for BCC. The object joiner resolves InvertGroup in its own module. */
void far InvertGroup(int group) {}
/* Local call target for BCC. The object joiner resolves InvertButton in its own module. */
void far InvertButton(int group) {}

/* Expand button group selections into a command buffer. Uses GroupButton and ExpandVar. */
char far * far SelectGroup(char far *text, int count, int far *groups)
{
    int textLen;  /* Text length */
    int varLen;  /* Result from strlen */
    char far *msgPtr;  /* Local copy of MessageBuf */
    char far *src;  /* Passed to ParseVar */
    char far *dst;  /* Destination */
    char far *token;  /* Passed to ExpandVar */
    char far *val;  /* Result from ExpandVar */
    char far *btnVal;  /* Btn value */
    char far *outBuf;  /* Passed to strlen */
    register int idx;
    int group;  /* Result from Digit36 */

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
                Message(373, BtngrpTxtChooseOneHilighted);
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
                            Message(373, BtngrpTxtChooseOneHilighted);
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
