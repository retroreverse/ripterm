/* Reset reply. */

extern unsigned char ReplyState;  /* Reply state shared across routines */
extern char ReplyFlag;  /* Shared by ResetReply and Terminal */
extern char ReplyCode;  /* Shared by ResetReply and Terminal */
extern char ReplyMode;  /* Shared by ResetReply and Terminal */
extern char ReplyEnd;  /* Shared by ResetReply and Terminal */

/* Reset reply. Called by Terminal. */
void far ResetReply(void)
{
    ReplyState = 0;
    ReplyFlag = 0;
    ReplyCode = 0;
    ReplyMode = 0;
    ReplyEnd = 0;
}
