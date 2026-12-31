/* Find topic. */

extern int TopicCount;
extern char far *WorkBuf;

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
