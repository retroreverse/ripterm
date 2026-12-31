/* Reset reply. */

extern unsigned char ReplyState;
extern char ReplyFlag;
extern char ReplyCode;
extern char ReplyMode;
extern char ReplyEnd;

void far ResetReply(void)
{
    ReplyState = 0;
    ReplyFlag = 0;
    ReplyCode = 0;
    ReplyMode = 0;
    ReplyEnd = 0;
}
