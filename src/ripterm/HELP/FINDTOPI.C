/* Find topic. */

extern int TopicCount;  /* Topic count shared across routines */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */

/* Find topic. Called by PushTopic. */
int far FindTopic(int topic)
{
    int i;

    i = 0;
    while (i < TopicCount) {
        if ((*(int far *)(WorkBuf + (i << 1) + 20000)) == topic) {
            return 1;
        }
        i++;
    }
    return 0;
}
