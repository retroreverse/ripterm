/* Keep a list of recently visited help topics. */

extern int TopicCount;
extern int *WorkBuf;
#define Topics (WorkBuf + 10000)

int FindTopic(int topic) { }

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
