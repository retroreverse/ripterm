/* Show help. */

typedef struct {
    int pad;
    int count;
} HelpHeader;

typedef struct {
    int pad1;
    int pad2;
    int topic;
    int left;
    int top;
    int right;
    int bottom;
} HelpLink;

extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern HelpHeader far *HelpBuf;
extern int LinkCount;
extern int HelpContentsRect;
extern int HelpCancelRect;
extern int HelpBackRect;
extern int TopicCount;
extern HelpLink far *HelpLinks;
extern char HelpTxtHelpKeywords[];
extern char HelpFmtCantViewHelpScreen[];
extern char HelpFmtItemDOutRange[];
extern char HelpFmtItemDDoesNotExist[];
extern int MouseEnabled;
extern int ShiftState;
extern int MaxY;
extern int MaxX;

void far bar(int left, int top, int right, int bottom);
int far bioskey(int cmd);
void far clearviewport(void);
void far SystemFace(void);
void far ColorText(int color, int x, int y, char far *text);
void far * far GetMemory(unsigned size);
void far KeyClick(void);
void far ClearView(void);
void far GetBounds(int far *l, int far *t, int far *r, int far *b);
void far RaiseEdge(int l, int t, int r, int b, int thick, int color);
void far ZoomBox(int x1, int y1, int x2, int y2, int x3, int y3,
                 int x4, int y4, int mode);
void far RaisedCorners(int l, int t, int r, int b);
void far LimitMouse(int l, int t, int r, int b);
void far GetMouse(int far *x, int far *y);
void far ShowMouse(void);
void far HideMouse(void);
int far LeftButton(void);
int far MouseShown(void);
void far MouseSwitch(int state);
void far MousePage(int page);
void far farfree(void far *block);
void far Message(int help, char far *fmt, ...);
int far DoDialog(void far *win, int x, int y, int count, void far *btns);
void far ShowButtons(void far *win, int count, void far *btns);
void far LowMemory(long size, char far *label);
void far HelpLine(int x, int y, char far *line);
char far * far ReadHelp(int topic);
void far setactivepage(int page);
void far setcolor(int color);
void far setfillstyle(int pattern, int color);
void far setmem(void far *dst, unsigned len, char val);
void far settextjustify(int horiz, int vert);
void far setviewport(int l, int t, int r, int b, int clip);
void far setvisualpage(int page);
char far * far strchr(const char far *s, int ch);
int far textwidth(const char far *s);

void far ClearTopics(void) {}
void far PushTopic(int topic) {}
int far PopTopic(void) {}
void far FreeLinks(void) {}
void far SelectLink(int idx) {}
void far ClearLink(int idx) {}
int far NextLink(int idx) {}
int far PrevLink(int idx) {}
int far LinkUp(int idx) {}
int far LinkDown(int idx) {}

void far ShowHelp(register int topic)
{
    char far *eol;
    char far *line;
    char far *cr;
    int oldLeft;
    int oldTop;
    int oldRight;
    int oldBottom;
    int mouseX;
    int mouseY;
    int key;
    int linkIdx;
    int wasShown;
    int wasEnabled;
    int choice;
    int nextIdx;
    int firstOpen;
    int btnCount;
    int titleWidth;
    int win[38];
    register int cur;

    firstOpen = 1;
    btnCount = 0;
    if (ViewBottom != MaxY || ViewTop != 0 || ViewLeft != 0 ||
        ViewRight != MaxX) {
        setviewport(ViewLeft = 0, ViewTop = 0, ViewRight = MaxX,
                    ViewBottom = MaxY, 1);
    }
    if (topic == -1)
        return;
    if ((HelpLinks = GetMemory(700)) == 0) {
        LowMemory(700L, HelpTxtHelpKeywords);
        return;
    }
    setmem(HelpLinks, 700, 0);
    ClearTopics();
    win[0] = 0;
    win[1] = 0;
    win[2] = MaxX;
    win[3] = MaxY;
    GetBounds(&oldLeft, &oldTop, &oldRight, &oldBottom);
    wasShown = MouseShown();
    wasEnabled = MouseEnabled;
    LimitMouse(0, 0, MaxX, MaxY + 1);
    MouseEnabled = 1;
    HideMouse();
    setactivepage(1);
    clearviewport();
    setvisualpage(1);
    MousePage(1);
    HideMouse();
    PushTopic(topic);
    for (;;) {
        if (topic == 1) {
            ClearTopics();
            PushTopic(topic);
        }
        if (topic == 1) {
            btnCount = 2;
        } else if (btnCount == 0 || TopicCount < 1) {
            btnCount = 2;
        } else {
            btnCount = 3;
        }
        if (btnCount == 3) {
            HelpContentsRect = 0x65;
            HelpCancelRect = 0x112;
            HelpBackRect = 0x1c1;
        } else {
            HelpContentsRect = 0x9e;
            HelpCancelRect = 0x186;
        }
        FreeLinks();
        if (topic == 0)
            break;
        if (HelpBuf->count <= topic) {
            Message(0x147, HelpFmtCantViewHelpScreen, topic);
            goto cleanup;
        }
        if (firstOpen) {
            ClearView();
            firstOpen = 0;
        }
        HideMouse();
        setfillstyle(1, 7);
        ZoomBox(MaxX / 2, MaxY / 2, MaxX / 2, MaxY / 2,
                0, 0, MaxX, MaxY, 1);
        HideMouse();
        bar(0, 0, MaxX, MaxY);
        RaiseEdge(7, 6, MaxX - 7, MaxY - 6, 7, 6);
        RaisedCorners(11, 9, MaxX - 11, MaxY - 9);
        RaiseEdge(21, 16, MaxX - 21, 32, 4, 3);
        if ((eol = strchr(line = ReadHelp(topic), '\n')) == 0) {
            eol = strchr(line, '\r');
        } else {
            cr = strchr(line, '\r');
            if (cr < eol)
                eol = cr;
        }
        if (eol != 0) {
            cur = 49;
            SystemFace();
            settextjustify(0, 0);
            *eol++ = 0;
            titleWidth = textwidth(line);
            ColorText(1, (MaxX - 14 - titleWidth) / 2, 29, line);
            setcolor(0);
            while (*eol != 0) {
                if (cur >= MaxY - 36)
                    break;
                line = eol;
                if ((eol = strchr(line, '\n')) == 0) {
                    eol = strchr(line, '\r');
                } else {
                    cr = strchr(line, '\r');
                    if (cr < eol)
                        eol = cr;
                }
                if (eol != 0) {
                    *eol++ = 0;
                    HelpLine(17, cur, line);
                } else {
                    HelpLine(17, cur, line);
                    break;
                }
                cur += 8;
            }
        } else {
            KeyClick();
        }
        ShowButtons(win, btnCount, &HelpContentsRect);
        MouseEnabled = 1;
        ClearLink(cur = 0);
        ShowMouse();
        for (;;) {
            if (bioskey(1)) {
                key = bioskey(1);
                ShiftState = bioskey(2);
                if ((key & 0xff) == 27) {
                    bioskey(0);
                    goto zoom_out;
                } else if ((key >> 8) == 0x4b) {
                    bioskey(0);
                    if (LinkCount == 0) {
                        KeyClick();
                        continue;
                    }
                    if ((nextIdx = PrevLink(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if ((nextIdx = LinkUp(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if (cur != 0 &&
                               (nextIdx = LinkDown(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else {
                        HideMouse();
                        SelectLink(cur);
                        if (--cur < 0)
                            cur = LinkCount - 1;
                        ClearLink(cur);
                        ShowMouse();
                    }
                } else if ((key >> 8) == 0x4d) {
                    bioskey(0);
                    if (LinkCount == 0) {
                        KeyClick();
                        continue;
                    }
                    if ((nextIdx = NextLink(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if ((nextIdx = LinkDown(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if (cur < LinkCount - 1 &&
                               (nextIdx = LinkUp(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else {
                        HideMouse();
                        SelectLink(cur);
                        if (++cur == LinkCount)
                            cur = 0;
                        ClearLink(cur);
                        ShowMouse();
                    }
                } else if ((key >> 8) == 0x48) {
                    bioskey(0);
                    if (LinkCount == 0) {
                        KeyClick();
                        continue;
                    }
                    if ((nextIdx = LinkUp(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if ((nextIdx = PrevLink(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if (cur != 0 &&
                               (nextIdx = NextLink(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else {
                        HideMouse();
                        SelectLink(cur);
                        if (--cur < 0)
                            cur = LinkCount - 1;
                        ClearLink(cur);
                        ShowMouse();
                    }
                } else if ((key >> 8) == 0x50) {
                    bioskey(0);
                    if (LinkCount == 0) {
                        KeyClick();
                        continue;
                    }
                    if ((nextIdx = LinkDown(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if ((nextIdx = NextLink(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else if (cur < LinkCount - 1 &&
                               (nextIdx = PrevLink(cur)) != -1) {
                        HideMouse();
                        SelectLink(cur);
                        ClearLink(cur = nextIdx);
                        ShowMouse();
                    } else {
                        HideMouse();
                        SelectLink(cur);
                        if (++cur == LinkCount)
                            cur = 0;
                        ClearLink(cur);
                        ShowMouse();
                    }
                } else if ((key >> 8) == 0x0f && (ShiftState & 3)) {
                    bioskey(0);
                    if (LinkCount == 0) {
                        KeyClick();
                        continue;
                    }
                    HideMouse();
                    SelectLink(cur);
                    if (--cur < 0)
                        cur = LinkCount - 1;
                    ClearLink(cur);
                    ShowMouse();
                } else if ((key >> 8) == 0x0f && !(ShiftState & 3)) {
                    bioskey(0);
                    if (LinkCount == 0) {
                        KeyClick();
                        continue;
                    }
                    HideMouse();
                    SelectLink(cur);
                    if (++cur == LinkCount)
                        cur = 0;
                    ClearLink(cur);
                    ShowMouse();
                } else if ((key >> 8) == 0x1c || (key >> 8) == 0x39) {
                    bioskey(0);
                    if (LinkCount == 0) {
                        if (btnCount == 3) {
                            topic = PopTopic();
                            HideMouse();
                            break;
                        } else {
                            topic = 1;
                            HideMouse();
                            break;
                        }
                    }
                    if (cur < LinkCount && LinkCount != 0) {
                        if (topic > 1)
                            PushTopic(topic);
                        topic = HelpLinks[cur].topic;
                        if (topic != 0)
                            break;
                        goto zoom_out;
                    }
                    Message(0x14a, HelpFmtItemDOutRange, cur);
                    KeyClick();
                } else if ((key >> 8) == 0x18) {
                    bioskey(0);
                    topic = 1;
                    HideMouse();
                    break;
                } else if ((key >> 8) == 0x2e) {
                    bioskey(0);
                    HideMouse();
                    goto zoom_out;
                } else if (btnCount == 3 && (key >> 8) == 0x30) {
                    bioskey(0);
                    topic = PopTopic();
                    HideMouse();
                    break;
                } else {
                    KeyClick();
                    bioskey(0);
                }
            } else if (LeftButton()) {
                GetMouse(&mouseX, &mouseY);
                choice = DoDialog(win, mouseX, mouseY, btnCount,
                                  &HelpContentsRect);
                switch (choice) {
                case 0:
                    topic = 1;
                    HideMouse();
                    break;
                case 1:
                    HideMouse();
                    goto zoom_out;
                case 2:
                    topic = PopTopic();
                    HideMouse();
                    break;
                default:
                    while (LeftButton())
                        ;
                    for (linkIdx = 0; linkIdx < LinkCount; linkIdx++) {
                        if (HelpLinks[linkIdx].left <= mouseX &&
                            HelpLinks[linkIdx].right >= mouseX &&
                            HelpLinks[linkIdx].top <= mouseY &&
                            HelpLinks[linkIdx].bottom >= mouseY) {
                            if (linkIdx < LinkCount && LinkCount != 0) {
                                if (topic > 1)
                                    PushTopic(topic);
                                topic = HelpLinks[linkIdx].topic;
                                if (topic != 0)
                                    goto next_topic;
                                goto zoom_out;
                            }
                            Message(0x148, HelpFmtItemDDoesNotExist,
                                    linkIdx);
                            KeyClick();
                            break;
                        }
                    }
                    if (linkIdx == LinkCount) {
click_bad:
                        KeyClick();
                    }
                    continue;
                }
                break;
            }
        }
next_topic:
        ;
    }
zoom_out:
    HideMouse();
    ZoomBox(MaxX / 2, MaxY / 2, MaxX / 2, MaxY / 2,
            0, 0, MaxX, MaxY, 0);
cleanup:
    HideMouse();
    MouseEnabled = wasEnabled;
    FreeLinks();
    HideMouse();
    MousePage(0);
    setactivepage(0);
    setvisualpage(0);
    LimitMouse(oldLeft, oldTop, oldRight, oldBottom);
    MouseSwitch(wasShown);
    ShowMouse();
    farfree(HelpLinks);
    HelpLinks = 0;
}
