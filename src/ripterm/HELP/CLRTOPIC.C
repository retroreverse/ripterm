/* Clear topics. */

extern int TopicCount;  /* Topic count shared across routines */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */

/* Clear topics. Called by ShowHelp. */
void far ClearTopics(void)
{
    int i;

    i = 0;  /* discard the back list */
    do {
        (*(int far *)(WorkBuf + (i << 1) + 20000)) = 0;
        i++;
    } while (i < 64);
    TopicCount = 0;
}
