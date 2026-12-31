/* Collect the file size and local modification time. */

extern long far localtime();
extern int far stat();
extern int far tolower();
extern long far PackDate();

void far FileStamp(char far *file)
{
    char far *timePtr;
    char far *pos;
    char clockBuf[8];
    char statBuf[22];

    pos = file + 12;
    while ((*(char far *)pos) != 0) {
        (*(char far *)pos) = (char)(tolower((*(signed char far *)pos)));
        (*(int *)(char *)&pos)++;
    }
    stat(file + 12, statBuf);
    (*(long far *)(file + 140)) = (*(long *)(statBuf + 14));
    timePtr = (char far *)localtime(clockBuf);
    (*(int far *)(file + 148)) = (*(int far *)(timePtr + 10)) + 1900;
    (*(int far *)(file + 150)) = (*(int far *)(timePtr + 8)) + 1;
    (*(int far *)(file + 152)) = (*(int far *)(timePtr + 6));
    (*(int far *)(file + 154)) = (*(int far *)(timePtr + 4));
    (*(int far *)(file + 156)) = (*(int far *)(timePtr + 2));
    (*(long far *)(file + 144)) = PackDate((*(int far *)(timePtr + 10)) +
        1900, (*(int far *)(timePtr + 8)) + 1, (*(int far *)(timePtr + 6)),
        (*(int far *)(timePtr + 4)), (*(int far *)(timePtr + 2)), ((*(int far
        *)(file + 158)) = (*(int far *)timePtr)));
}
