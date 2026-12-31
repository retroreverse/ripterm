/* Keep a list of recently visited help topics. */

extern int TopicCount;  /* Topic count shared across routines */
extern int *WorkBuf;  /* Working buffer used by AboutPanel */
#define Topics (WorkBuf + 10000)

/* Local call target for BCC. The object joiner resolves FindTopic in its own module. */
int FindTopic(int topic) { }

/* Keep a list of recently visited help topics. Calls FindTopic. */
void PushTopic(int topic)
{
    int i;

    if (TopicCount > 0 && FindTopic(topic))
        return;
    if (TopicCount == 64) {
        for (i = 0; i < 62; i++)
            Topics[i] = Topics[i + 1];
        Topics[TopicCount - 1] = topic;
    } else
        Topics[TopicCount++] = topic;
}
