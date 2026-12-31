/* Send group. */

extern char BtngrpTxtChooseOneHilighted[];  /* Display text for SelectGroup */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */
extern char far *ButtonText[];  /* Button text shared across routines */

void far SendHost(char far *text);
int far ParseVar(char far *src, char far **name);
int far NextToken(char far *src, char far **name);
char far * far ExpandVar(char far *name);
void far ShowMouse(void);
void far HideMouse(void);
void far Message(int help, char far *text);
unsigned int far strlen(const char far *s);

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

/* Send group. Uses IsDigit36 and SendHost. */
void far SendGroup(char far *src)
{
    char far *dst;  /* Destination */
    char far *val;  /* Result from ExpandVar */
    char far *token;  /* Passed to strlen */
    char far *outBuf;  /* Passed to SendHost */
    int len;  /* Result from strlen */
    int group;  /* Result from Digit36 */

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
                        Message(373, BtngrpTxtChooseOneHilighted);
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
