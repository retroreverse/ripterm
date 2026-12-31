/* Clear topics. */

extern int TopicCount;
extern char far *WorkBuf;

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
