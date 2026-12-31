/* RIP button labels and icons. */

#pragma option -a-

typedef struct {
    int x1;  /* Left coordinate */
    int y1;  /* Top coordinate */
    int x2;  /* Right coordinate */
    int y2;  /* Bottom coordinate */
    int hotKey;  /* Hot key */
    int flags;  /* Option bits */
} ButtonArg;

typedef struct {
    unsigned char ascent;  /* Ascent */
    unsigned char pad1;  /* Layout padding */
    unsigned char base;  /* Base address */
    unsigned char descent;  /* Descent */
} FontMetrics;

typedef struct {
    int x1;  /* Left coordinate */
    int y1;  /* Top coordinate */
    int x2;  /* Right coordinate */
    int y2;  /* Bottom coordinate */
    unsigned int flags;  /* Option bits */
    int sticky;  /* Sticky */
    int invert;  /* Invert */
    char active;  /* Active */
    char hotKey;  /* Hot key */
    int group;  /* Group */
    char pressed;  /* Pressed */
    char far *hostCmd;  /* Host command */
    char far *iconName;  /* Icon name */
    int pad1;  /* Layout padding */
    int labelPos;  /* Label position */
    int bevelSize;  /* Bevel size */
    int brightCol;  /* Bright column */
    int surfaceCol;  /* Surface column */
    int borderCol;  /* Border column */
    int hotCol;  /* Hot column */
    int darkCol;  /* Dark column */
    int textCol;  /* Text column */
    int shadowCol;  /* Shadow column */
    int textFace;  /* Text face */
    int charSize;  /* Character size */
    char far *label;  /* Label */
    int state;  /* State */
    int flags2;  /* Flags 2 */
    char pad2[4];  /* Layout padding */
    char optFlags;  /* Opt flags */
    int labelX;  /* Label x */
    int labelY;  /* Label y */
    int underX;  /* Under x */
    int underY;  /* Under y */
} RipButton;

#pragma option -a.

extern char ButtonFlag;  /* Shared by DrawButton and RipCommand */
extern int ButtonValue;  /* Shared by DrawButton and RipCommand */
extern int DrawButtonValue;  /* Referenced by DrawButton */
extern int DrawButtonValue2;  /* Referenced by DrawButton */
extern unsigned int DrawButtonValue3;  /* Referenced by DrawButton */
extern int DrawButtonValue4;  /* Referenced by DrawButton */
extern int DrawButtonValue5;  /* Referenced by DrawButton */
extern int DrawButtonValue6;  /* Referenced by DrawButton */
extern int DrawButtonValue7;  /* Referenced by DrawButton */
extern int TermTxtBackspace;  /* Display text for DrawButton */
extern int TermTxtBell;  /* Display text for DrawButton */
extern int DrawButtonValue8;  /* Referenced by DrawButton */
extern int DrawButtonValue9;  /* Referenced by DrawButton */
extern int DrawButtonValue10;  /* Referenced by DrawButton */
extern int TermTxtBell2;  /* Display text for DrawButton */
extern RipButton far *Buttons;  /* Buttons shared across routines */
extern char far *TransferBuf;  /* Working buffer used by DrawButton */
extern int TextFace;  /* Text face shared across routines */
extern int CharSize;  /* Character size shared across routines */
extern char far *HostBuffer;  /* Host buffer shared across routines */
extern int far *ClipImage;  /* Clip image shared across routines */
extern unsigned char ButtonCount;  /* Button count shared across routines */
extern int GraphLeft;  /* Graph left shared across routines */
extern int GraphTop;  /* Graph top shared across routines */
extern int GraphRight;  /* Graph right shared across routines */
extern int GraphBottom;  /* Graph bottom shared across routines */
extern unsigned int ClipReady;  /* Clip ready shared across routines */
extern int ClipWidth;  /* Clip width shared across routines */
extern int ClipHeight;  /* Clip height shared across routines */
extern char ButtonTxtIcn[];  /* Display text for DrawButton */
extern char ButtonTxtHic[];  /* Display text for DrawButton */
extern char ButtonTxtButtonIcon[];  /* Display text for DrawButton */
extern char ButtonTxtHostCommand[];  /* Display text for DrawButton */
extern char ButtonTxtIconName[];  /* Display text for DrawButton */
extern char ButtonTxtButtonLabel[];  /* Display text for DrawButton */
extern char ButtonTxtRmf[];  /* Display text for DrawButton */
extern char ButtonTxtText[];  /* Display text for DrawButton */
extern char ButtonTxtApp[];  /* Display text for DrawButton */
extern char ButtonTxtReset[];  /* Display text for DrawButton */
extern char ButtonTxtMkill[];  /* Display text for DrawButton */
extern char ButtonData[];  /* Shared by DrawButton and ScanParam */
extern int far *WorkBuf;  /* Working buffer used by AboutPanel */
extern int CurrentChoice;  /* Current choice shared across routines */
extern FontMetrics far *RiptablePtr;  /* Shared by DrawButton and ParamSize */

void far bar(int left, int top, int right, int bottom);
int far close(int fd);
char far * far FindNoCase(char far *s, char far *sub);
void far JustifyLeft(void);
void far ColorText(int color, int x, int y, char far *text);
int far ButtonColor(int color, int pressed, int mode);
void far SortCorners(int far *x1, int far *y1, int far *x2, int far *y2);
void far * far GetMemory(unsigned size);
void far LimitText(char far *s, int max);
void far ExpandHost(char far *src, char far *dst, int max);
void far ButtonCommand(char far *cmd, int idx);
void far KeyClick(void);
void far WarningBell(void);
void far Thump(void);
void far ApplyPen(void);
int far CheckPath(char far *path);
int far ScanParam(char far *s);
int far ParamSize(void);
void far DrawBorder(int x1, int y1, int x2, int y2, int c1, int c2);
void far DrawLine(int x1, int y1, int x2, int y2, int c1, int c2, int c3);
void far FindField(char far *src, char far **f1, char far **f2, char far **f3);
char far * far FindIcon(char far *name);
void far MissingIcon(int x, int y, char far *label, char far *name);
void far GetImage(int x1, int y1, int x2, int y2, void far *buf);
void far Bevel(int x1, int y1, int x2, int y2, int bx, int by,
               int c1, int c2, int c3, int mode);
void far farfree(void far *block);
long far filelength(int fd);
unsigned far imagesize(int x1, int y1, int x2, int y2);
void far line(int x1, int y1, int x2, int y2);
void far LowMemory(long size, char far *label);
int far open(const char far *path, int mode);
void far putimage(int x, int y, void far *buf, int op);
void far rectangle(int x1, int y1, int x2, int y2);
void far setcolor(int color);
void far setfillstyle(int pattern, int color);
void far setlinestyle(int style, unsigned pattern, int thickness);
void far setmem(void far *dst, unsigned len, char val);
void far settextstyle(int font, int dir, int size);
void far setwritemode(int mode);
int far sprintf(char far *dst, const char far *fmt, ...);
char far * far strcat(char far *dst, const char far *src);
char far * far strchr(const char far *s, int ch);
char far * far strcpy(char far *dst, const char far *src);
unsigned far strlen(const char far *s);
char far * far strncpy(char far *dst, const char far *src, unsigned n);
char far * far strstr(const char far *s1, const char far *s2);
char far * far strupr(char far *s);
int far textwidth(const char far *s);
int far toupper(int ch);
int far read(int fd, void far *buf, unsigned len);

/* RIP button labels and icons. Uses FindField and ButtonCommand. */
void far DrawButton(ButtonArg far *arg, char far *text, int record)
{
    unsigned size;  /* Result from filelength */
    int height, width, x1, x2, y1, y2;  /* Local copy of DrawButtonValue, Local copy of ButtonValue */
    int fontH, brightCol, darkCol;  /* Result from ParamSize, Result from ButtonColor */
    int boxX1, boxY1, boxX2, boxY2;  /* Passed to imagesize, Box y1, Box x2, Box y2 */
    int hotIdx, textX, textW, labelX, labelY, surfaceCol;  /* hot index, text x, text w, label x, label y, surface column */
    char hotKey;  /* Result from toupper */
    char far *cmdCopy;  /* Result from strchr */
    char far *iconCopy;  /* Result from GetMemory */
    char far *labelCopy;  /* Result from GetMemory */
    char far *iconName;  /* Local copy of TransferBuf */
    char far *label;  /* Local copy of HostBuffer */
    char far *hostCmd;  /* Passed to strlen */
    char far *iconPath;  /* Result from FindIcon */
    char far *hicPos;  /* Result from strstr */
    int pressed;  /* Pressed */
    int baseX, baseW, flags2, fd, underX;  /* Base x, Base w, Local copy of DrawButtonValue9, Result from open, Passed to line */
    char far *runCmd;  /* Passed to FindNoCase */
    char far *tempCmd;  /* Result from GetMemory */
    int invertText;  /* Invert text */
    char far *extPos;  /* Result from strstr */
    int hasHic;  /* Has hic */
    char fieldBuf[256];  /* Passed to strcpy */
    char workStr[256];  /* Passed to setmem */
    char iconBuf[80];  /* Passed to strcpy */
    int textY;  /* Text y */
    unsigned int flags;  /* Local copy of DrawButtonValue3 */

    tempCmd = 0;
    strcpy(fieldBuf, text);
    FindField(fieldBuf, &iconName, &label, &hostCmd);
    setwritemode(0);
    setlinestyle(0, 0, 1);
    pressed = arg->flags & 1;
    flags = DrawButtonValue3;
    flags2 = DrawButtonValue9;
    if (flags & 2)
        invertText = pressed;
    else
        invertText = 0;
    if (ButtonFlag == 0) {
        KeyClick();
        ApplyPen();
        return;
    }
    if (flags & 1) {
        if (!ClipReady) {
            KeyClick();
            ApplyPen();
            return;
        }
        x1 = arg->x1;
        y1 = arg->y1;
        width = ClipImage[0] + 1;
        height = ClipImage[1] + 1;
        x2 = x1 + width - 1;
        y2 = y1 + height - 1;
        putimage(x1, y1, ClipImage, pressed ? 4 : 0);
    } else if (flags & 0x80) {
        hasHic = 0;
        x1 = arg->x1;
        y1 = arg->y1;
        if (iconName == 0 || !*iconName) {
            KeyClick();
            ApplyPen();
            return;
        }
        if (CheckPath(iconName)) {
            Thump();
            ApplyPen();
            return;
        }
        strcpy(TransferBuf, iconName);
        iconName = TransferBuf;
        if (strchr(iconName, '.') == 0)
            strcat(iconName, ButtonTxtIcn);
        strcpy(iconBuf, iconName);
        strupr(iconBuf);
        if (pressed &&
            ((extPos = strstr(iconBuf, ButtonTxtIcn)) != 0 ||
             strchr(iconBuf, '.') == 0) &&
            (flags & 0x1000)) {
            if (strchr(iconBuf, '.') == 0) {
                strcpy(HostBuffer, iconBuf);
                strcat(iconBuf, ButtonTxtHic);
                iconPath = FindIcon(iconBuf);
                if ((fd = open(iconPath, 0x8001)) == -1) {
                    strcpy(iconBuf, HostBuffer);
                    strcat(iconBuf, ButtonTxtIcn);
                    iconPath = FindIcon(iconBuf);
                } else {
                    hasHic = 1;
                }
            } else {
                sprintf(extPos, ButtonTxtHic);
                iconPath = FindIcon(iconBuf);
                if ((fd = open(iconPath, 0x8001)) == -1) {
                    sprintf(extPos, ButtonTxtIcn);
                    iconPath = FindIcon(iconBuf);
                } else {
                    hasHic = 1;
                }
            }
        } else {
            iconPath = FindIcon(iconName);
        }
        if (strchr(iconPath, '.') == 0)
            strcat(iconPath, ButtonTxtIcn);
        if (!hasHic && (fd = open(iconPath, 0x8001)) == -1) {
            MissingIcon(x1, y1, ButtonTxtButtonIcon, iconName);
            ApplyPen();
            return;
        }
        if ((size = (unsigned)filelength(fd)) < 5 || size > 32000 ||
            read(fd, WorkBuf, size) != (int)size) {
            close(fd);
            ApplyPen();
            return;
        }
        close(fd);
        width = WorkBuf[0] + 1;
        height = WorkBuf[1] + 1;
        x2 = x1 + width - 1;
        y2 = y1 + height - 1;
        putimage(x1, y1, WorkBuf, (hasHic || !pressed) ? 0 : 4);
    } else if (flags & 0x100) {
        setfillstyle(1, ButtonColor(TermTxtBell, pressed, 1));
        x1 = arg->x1;
        y1 = arg->y1;
        if (DrawButtonValue > 0 && ButtonValue > 0) {
            width = ButtonValue;
            height = DrawButtonValue;
        } else {
            x2 = arg->x2;
            y2 = arg->y2;
            SortCorners(&x1, &y1, &x2, &y2);
            width = x2 - x1;
            height = y2 - y1;
        }
        x2 = x1 + width - 1;
        y2 = y1 + height - 1;
        bar(x1, y1, x2, y2);
    } else {
        ApplyPen();
        return;
    }
    brightCol = ButtonColor(DrawButtonValue7, pressed, 1);
    darkCol = ButtonColor(TermTxtBackspace, pressed, 1);
    surfaceCol = ButtonColor(TermTxtBell2, pressed, 1);
    if (flags & 8)
        DrawBorder(x1, y1, x2, y2, brightCol, darkCol);
    if (flags & 0x8000)
        DrawLine(x1, y1, x2, y2, darkCol, surfaceCol, brightCol);
    baseX = x1;
    baseW = width;
    if (flags & 0x200) {
        Bevel(x1, y1, x2, y2, DrawButtonValue4, DrawButtonValue4,
              brightCol, darkCol, surfaceCol, 1);
        width += DrawButtonValue4 * 2;
        height += DrawButtonValue4 * 2;
        x1 -= DrawButtonValue4;
        y1 -= DrawButtonValue4;
        x2 += DrawButtonValue4;
        y2 += DrawButtonValue4;
    }
    boxX1 = x1;
    boxY1 = y1;
    boxX2 = x2;
    boxY2 = y2;
    if (flags & 0x10) {
        setcolor(0);
        rectangle(x1 - 1, y1 - 1, x2 + 1, y2 + 1);
        Bevel(x1 - 1, y1 - 1, x2 + 1, y2 + 1, 1, 1,
              TermTxtBackspace, DrawButtonValue7, TermTxtBell2, 1);
        x1 -= 2;
        y1 -= 2;
        x2 += 2;
        y2 += 2;
    }
    if (flags & 0x40) {
        size = imagesize(boxX1, boxY1, boxX2, boxY2);
        if (size == 0xffff || size > 0xfffc) {
            KeyClick();
        } else {
            GetImage(ClipWidth = boxX1, ClipHeight = boxY1,
                     boxX2, boxY2, ClipImage);
            ClipWidth += GraphLeft;
            ClipHeight += GraphTop;
            ClipReady = size;
            flags &= 0x7c37;
            flags |= 1;
            DrawButtonValue3 = flags;
        }
    }
    if (label != 0 && *label != 0 &&
        DrawButtonValue2 >= 0 && DrawButtonValue2 <= 4) {
        ExpandHost(label, HostBuffer, 80);
        LimitText(HostBuffer, 80);
        label = HostBuffer;
        settextstyle(TextFace, 0, CharSize);
        JustifyLeft();
        textW = textwidth(label);
        fontH = ParamSize();
        switch (DrawButtonValue2) {
        case 0:
            if (flags2 & 8) {
                if (flags & 8)
                    textX = x1 + 20;
                else
                    textX = x1 + 10;
            } else if (flags2 & 0x10) {
                if (flags & 8)
                    textX = x1 + width - textW - 20;
                else
                    textX = x1 + width - textW - 10;
            } else {
                textX = baseX + (baseW - textW) / 2;
            }
            textY = y1 - 5 - fontH;
            if (ScanParam(label) && (flags & 0x2000))
                textY -= RiptablePtr->descent - RiptablePtr->base;
            break;
        case 1:
            if (ScanParam(label) && (flags & 0x2000))
                fontH += RiptablePtr->descent - RiptablePtr->base;
            textX = x1 - textW - 8;
            textY = y1 + (height - fontH) / 2 + 2;
            if (flags & 0x800)
                textY--;
            if (ScanParam(label))
                textY += (RiptablePtr->descent - RiptablePtr->base) / 2;
            break;
        case 2:
            if (ScanParam(label) && (flags & 0x2000))
                fontH += RiptablePtr->descent - RiptablePtr->base;
            if (flags2 & 8) {
                if (flags & 8)
                    textX = x1 + 20;
                else
                    textX = x1 + 10;
            } else if (flags2 & 0x10) {
                if (flags & 8)
                    textX = x1 + width - textW - 20;
                else
                    textX = x1 + width - textW - 10;
            } else {
                textX = baseX + (baseW - textW) / 2;
            }
            textY = y1 + (height - fontH) / 2 + 1;
            break;
        case 3:
            if (ScanParam(label) && (flags & 0x2000))
                fontH += RiptablePtr->descent - RiptablePtr->base;
            textX = x2 + 8;
            textY = y1 + (height - fontH) / 2 + 2;
            if (flags & 0x800)
                textY--;
            if (ScanParam(label))
                textY += (RiptablePtr->descent - RiptablePtr->base) / 2;
            break;
        case 4:
            if (flags2 & 8) {
                if (flags & 8)
                    textX = x1 + 20;
                else
                    textX = x1 + 10;
            } else if (flags2 & 0x10) {
                if (flags & 8)
                    textX = x1 + width - textW - 20;
                else
                    textX = x1 + width - textW - 10;
            } else {
                textX = baseX + (baseW - textW) / 2;
            }
            textY = y2 + 3;
            break;
        }
        if (flags & 0x10)
            textY += 2;
        if (flags & 1) {
            if (!ScanParam(label))
                textY--;
        } else if (flags & 0x180) {
            textY--;
        }
        labelX = textX;
        labelY = textY - RiptablePtr->ascent;
        if (flags & 0x20) {
            ColorText(ButtonColor(DrawButtonValue6, invertText, 1),
                      textX + 1, textY + 1 - RiptablePtr->ascent, label);
        }
        if ((flags2 & 2) && arg->hotKey > 0) {
            hotKey = (char)arg->hotKey;
            setmem(workStr, 256, 0);
            strncpy(workStr, label, 255);
            strupr(workStr);
            hotKey = (char)toupper(hotKey);
            if ((cmdCopy = strchr(workStr, hotKey)) != 0) {
                if (cmdCopy == workStr) {
                    workStr[0] = label[0];
                    workStr[1] = 0;
                    ColorText(ButtonColor(DrawButtonValue10, invertText, 1),
                              textX, textY - RiptablePtr->ascent, workStr);
                    ColorText(ButtonColor(DrawButtonValue5, invertText, 1),
                              textX + textwidth(workStr),
                              textY - RiptablePtr->ascent, label + 1);
                } else {
                    setmem(workStr, 256, 0);
                    strncpy(workStr, label, (unsigned)(cmdCopy - workStr));
                    CurrentChoice = textwidth(workStr);
                    ColorText(ButtonColor(DrawButtonValue5, invertText, 1),
                              textX, textY - RiptablePtr->ascent, workStr);
                    workStr[0] = label[(unsigned)(cmdCopy - workStr)];
                    workStr[1] = 0;
                    ColorText(ButtonColor(DrawButtonValue10, invertText, 1),
                              textX + CurrentChoice,
                              textY - RiptablePtr->ascent, workStr);
                    CurrentChoice += textwidth(workStr);
                    strcpy(workStr, label + (unsigned)(cmdCopy - workStr) + 1);
                    if (workStr[0] != 0) {
                        ColorText(ButtonColor(DrawButtonValue5, invertText, 1),
                                  textX + CurrentChoice,
                                  textY - RiptablePtr->ascent, workStr);
                    }
                }
            } else {
                ColorText(ButtonColor(DrawButtonValue5, invertText, 1),
                          textX, textY - RiptablePtr->ascent, label);
            }
        } else {
            ColorText(ButtonColor(DrawButtonValue5, invertText, 1),
                      textX, textY - RiptablePtr->ascent, label);
        }
        if (arg->hotKey > 0 && (flags & 0x400) && (flags & 0x800)) {
            hotKey = (char)arg->hotKey;
            setmem(workStr, 256, 0);
            strncpy(workStr, label, 255);
            strupr(workStr);
            hotKey = (char)toupper(hotKey);
            if ((cmdCopy = strchr(workStr, hotKey)) != 0) {
                hotIdx = (int)(cmdCopy - workStr);
                setmem(workStr, 256, 0);
                if (hotIdx == 0) {
                    workStr[0] = label[0];
                    textW = textwidth(workStr);
                } else if (hotIdx < 255) {
                    strncpy(workStr, label, hotIdx);
                    textX += textwidth(workStr);
                    workStr[0] = label[hotIdx];
                    workStr[1] = 0;
                    textW = textwidth(workStr);
                }
                if (ButtonData[label[hotIdx]] != 0) {
                    underX = textX;
                    textY = textY +
                        (RiptablePtr->descent - RiptablePtr->ascent) + 3;
                    if (flags & 0x20) {
                        setcolor(ButtonColor(DrawButtonValue6, pressed, 1));
                        line(underX + 1, textY + 1,
                             underX + textW - (TextFace == 0 ? CharSize : 1),
                             textY + 1);
                    }
                    setcolor(ButtonColor(DrawButtonValue10, pressed, 1));
                    line(underX, textY,
                         underX + textW - 1 - (TextFace == 0 ? CharSize : 1),
                         textY);
                } else {
                    underX = textX;
                    textY = textY +
                        (RiptablePtr->base - RiptablePtr->ascent) + 3;
                    if (flags & 0x20) {
                        setcolor(ButtonColor(DrawButtonValue6, pressed, 1));
                        line(underX + 1, textY + 1,
                             underX + textW - (TextFace == 0 ? CharSize : 1),
                             textY + 1);
                    }
                    setcolor(ButtonColor(DrawButtonValue10, pressed, 1));
                    line(underX, textY,
                         underX + textW - 1 - (TextFace == 0 ? CharSize : 1),
                         textY);
                }
                Buttons[ButtonCount].underX = underX;
                Buttons[ButtonCount].underY = textY;
            }
        }
    }
    if (record && (flags & 0x40)) {
        flags &= 0x7c37;
        flags |= 1;
    }
    if ((flags & 0x400) && ButtonCount < 128 && record) {
        iconCopy = 0;
        if ((cmdCopy = GetMemory(strlen(hostCmd) + 1)) == 0) {
            WarningBell();
            LowMemory((unsigned long)strlen(hostCmd) + 1,
                      ButtonTxtHostCommand);
        } else {
            strcpy(cmdCopy, hostCmd);
        }
        if ((flags & 0x80) && strlen(iconName) != 0) {
            if ((iconCopy = GetMemory(strlen(iconName) + 1)) == 0) {
                WarningBell();
                LowMemory((unsigned long)strlen(iconName) + 1,
                          ButtonTxtIconName);
            } else {
                strcpy(iconCopy, iconName);
            }
            strupr(iconCopy);
            if ((hicPos = strstr(iconCopy, ButtonTxtHic)) != 0)
                strcpy(hicPos, ButtonTxtIcn);
        }
        labelCopy = 0;
        if (label != 0 && *label != 0) {
            if ((labelCopy = GetMemory(strlen(label) + 1)) == 0) {
                WarningBell();
                LowMemory((unsigned long)strlen(label) + 1,
                          ButtonTxtButtonLabel);
            } else {
                strcpy(labelCopy, label);
            }
        }
        SortCorners(&boxX1, &boxY1, &boxX2, &boxY2);
        Buttons[ButtonCount].x1 = GraphLeft + boxX1;
        Buttons[ButtonCount].y1 = GraphTop + boxY1;
        Buttons[ButtonCount].x2 = GraphLeft + boxX2;
        Buttons[ButtonCount].y2 = GraphTop + boxY2;
        if (Buttons[ButtonCount].x1 > GraphRight)
            Buttons[ButtonCount].x1 = GraphRight;
        if (Buttons[ButtonCount].y1 > GraphBottom)
            Buttons[ButtonCount].y1 = GraphBottom;
        if (Buttons[ButtonCount].x2 > GraphRight)
            Buttons[ButtonCount].x2 = GraphRight;
        if (Buttons[ButtonCount].y2 > GraphBottom)
            Buttons[ButtonCount].y2 = GraphBottom;
        Buttons[ButtonCount].flags = flags;
        Buttons[ButtonCount].active = 1;
        Buttons[ButtonCount].hotKey = (char)arg->hotKey;
        Buttons[ButtonCount].group = DrawButtonValue8;
        Buttons[ButtonCount].pressed = (char)pressed;
        Buttons[ButtonCount].hostCmd = cmdCopy;
        Buttons[ButtonCount].iconName = iconCopy;
        Buttons[ButtonCount].bevelSize = DrawButtonValue4;
        Buttons[ButtonCount].brightCol = DrawButtonValue7;
        Buttons[ButtonCount].surfaceCol = TermTxtBell;
        Buttons[ButtonCount].darkCol = TermTxtBackspace;
        Buttons[ButtonCount].textCol = DrawButtonValue5;
        Buttons[ButtonCount].shadowCol = DrawButtonValue6;
        Buttons[ButtonCount].textFace = TextFace;
        Buttons[ButtonCount].charSize = CharSize;
        Buttons[ButtonCount].label = labelCopy;
        Buttons[ButtonCount].state = 0;
        Buttons[ButtonCount].flags2 = flags2;
        Buttons[ButtonCount].borderCol = TermTxtBell2;
        Buttons[ButtonCount].hotCol = DrawButtonValue10;
        Buttons[ButtonCount].labelPos = DrawButtonValue2;
        Buttons[ButtonCount].optFlags = (char)(arg->flags & 2);
        Buttons[ButtonCount].labelX = GraphLeft + labelX;
        Buttons[ButtonCount].labelY = GraphTop + labelY;
        if (Buttons[ButtonCount].labelX > GraphRight)
            Buttons[ButtonCount].labelX = GraphRight;
        if (Buttons[ButtonCount].labelY > GraphBottom)
            Buttons[ButtonCount].labelY = GraphBottom;
        if (!(flags & 0x200))
            Buttons[ButtonCount].bevelSize = 0;
        if (flags & 0x1000)
            Buttons[ButtonCount].flags |= 0x1000;
        if (flags & 2)
            Buttons[ButtonCount].sticky = 1;
        else
            Buttons[ButtonCount].sticky = 0;
        if (flags & 4)
            Buttons[ButtonCount].invert = 1;
        else
            Buttons[ButtonCount].invert = 0;
        if (pressed && ((flags & 0x4000) || (flags2 & 1))) {
            if ((runCmd = Buttons[ButtonCount].hostCmd) != 0) {
                if (FindNoCase(runCmd, ButtonTxtRmf) ||
                    FindNoCase(runCmd, ButtonTxtText) ||
                    FindNoCase(runCmd, ButtonTxtApp) ||
                    FindNoCase(runCmd, ButtonTxtReset) ||
                    FindNoCase(runCmd, ButtonTxtMkill)) {
                    if ((tempCmd = GetMemory(strlen(runCmd) + 1)) != 0) {
                        strcpy(tempCmd, runCmd);
                        runCmd = tempCmd;
                    }
                }
                ButtonCommand(runCmd, ButtonCount);
                if (tempCmd != 0)
                    farfree(tempCmd);
            }
        }
        ButtonCount++;
    }
    ApplyPen();
}
