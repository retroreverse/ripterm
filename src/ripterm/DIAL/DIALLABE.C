/* Dial labels. */

extern char DialTxtSystem[];
extern char DialTxtPhone[];
extern char DialTxtAttempt[];
extern char DialTxtStarted[];
extern char DialTxtCurrent[];
extern char DialTxtRemain[];
extern char DialTxtMessage[];
extern int far JustifyLeft();
extern int far SystemFace();

int far DialField() { }

void far DialLabels(int value, int count, int limit, int mode)
{
    if (mode) ;
    if (limit) ;
    SystemFace();
    JustifyLeft();
    DialField(value + 88, count + 16, value + 341, count + 28, 62,
        DialTxtSystem);
    DialField(value + 88, count + 34, value + 341, count + 46, 70,
        DialTxtPhone);
    DialField(value + 419, count + 34, value + 462, count + 46, 66,
        DialTxtAttempt);
    DialField(value + 88, count + 52, value + 156, count + 64, 70,
        DialTxtStarted);
    DialField(value + 271, count + 52, value + 341, count + 64, 61,
        DialTxtCurrent);
    DialField(value + 419, count + 52, value + 462, count + 64, 66,
        DialTxtRemain);
    DialField(value + 88, count + 72, value + 475, count + 84, 70,
        DialTxtMessage);
}
