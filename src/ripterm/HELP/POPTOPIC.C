/* Pop topic. */

extern int TopicCount;  /* Topic count shared across routines */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */

/* Pop topic. Called by ShowHelp. */
int far PopTopic(void)
{
    int i;

    i = 0;
    if (TopicCount >= 1) {
        i = (*(int far *)(WorkBuf + ((TopicCount - 1) << 1) + 20000));
        TopicCount--;
        (*(int far *)(WorkBuf + (TopicCount << 1) + 20000)) = 0;
    }
    return i;
}
