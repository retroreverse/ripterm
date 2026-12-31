/* Title rect. */

extern int EditWidth;
extern int EditHeight;

void far TitleRect(int window, int flags, int title, int mode, char far
    *endPtr, char far *endPtr2, char far *endPtr3, char far *endPtr4)
{
    (*(int far *)endPtr) = window - 5;
    (*(int far *)endPtr2) = (flags - EditHeight) - 3;
    (*(int far *)endPtr3) = (window + ((title + (mode == 0)) * EditWidth)) + 4;
    (*(int far *)endPtr4) = flags + 4;
}
