/* Send group. */

extern char BtngrpTxtChooseOneHilighted[];
extern char far *WorkBuf;
extern char far *ButtonText[];

void far SendHost(char far *text);
int far ParseVar(char far *src, char far **name);
int far NextToken(char far *src, char far **name);
char far * far ExpandVar(char far *name);
void far ShowMouse(void);
void far HideMouse(void);
void far Message(int help, char far *text);
unsigned int far strlen(const char far *s);

int far IsDigit36(char ch) {}
int far Digit36(char ch) {}
int far GroupButton(int group) {}
void far InvertGroup(int group) {}
void far InvertButton(int group) {}

void far SendGroup(char far *src)
{
    char far *dst;
    char far *val;
    char far *token;
    char far *outBuf;
    int len;
    int group;

    outBuf = WorkBuf + 15000;
    dst = outBuf;
    while (*src != 0) {
        if (*src == '$') {
            if (src[1] == '?' && IsDigit36(src[2]) && src[3] == '$') {
                group = Digit36(src[2]);
                if (ButtonText[group] == 0) {
                    if (GroupButton(group)) {
                        HideMouse();
                        InvertGroup(-1);
                        InvertButton(group);
                        ShowMouse();
                        Message(0x175, BtngrpTxtChooseOneHilighted);
                        return;
                    }
                    src += 4;
                    continue;
                }
                val = ButtonText[group];
                while (*val != 0) {
                    *dst = *val;
                    val++;
                    dst++;
                }
                src += 4;
            } else if (NextToken(src, &token)) {
                src += strlen(token) + 3;
            } else if (ParseVar(src, &token)) {
                val = ExpandVar(token);
                len = strlen(token);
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
                src += len + 2;
            } else {
                *dst = *src;
                src++;
                dst++;
            }
            *dst = 0;
        } else {
            *dst = *src;
            src++;
            dst++;
        }
        *dst = 0;
    }
    SendHost(outBuf);
}
