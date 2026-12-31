/* Confirm a host request before sending local files. */

extern char far *ComPort;  /* Com port shared across routines */
extern char DataSecurity;  /* Data security shared across routines */
extern char AutorecvTxtText[];  /* Display text for HostTransfer */
extern char AutorecvTxtUploadFileS[];  /* Display text for HostTransfer */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */
extern int far delay();
extern int far sprintf();
extern int far strlen();
extern long far strstr();
extern int far KeyClick();
extern int far YesNo();

/* Local call target for BCC. The object joiner resolves AutoTransfer in its own module. */
int far AutoTransfer() { }

/* Confirm a host request before sending local files. Uses KeyClick and AutoTransfer. */
void far HostTransfer(char far *request, long text)
{
    int upload, protocol;  /* Passed to AutoTransfer, Protocol */
    int mode;  /* Operating mode */
    int answer;  /* Result from YesNo */
    char far *fileName;  /* Result from strstr */

    upload = (*(int far *)request);
    protocol = (*(int far *)(request + 2));
    mode = (*(int far *)(request + 4));
    fileName = (char far *)strstr(text, AutorecvTxtText);
    if (protocol < 0 || protocol >= 8) {
    doKeyClick:;
        KeyClick();
    } else {
        if (mode < 0 || mode > 5 || !fileName || !(*(signed char far
            *)fileName)) {
            goto doKeyClick;
        }
        if ((*(long *)&fileName) == text) {
            fileName = (char far *)0L;
        } else {
            (*(char far *)fileName) = 0;
            fileName = (*(char far * *)&text);
        }
        if (!upload && !fileName && protocol < 5) {
            goto doKeyClick;
        }
        if (upload && DataSecurity != 0) {
            sprintf(WorkBuf, AutorecvTxtUploadFileS, fileName);
            if (((unsigned)(strlen(WorkBuf))) > 60) {
                (*(char far *)(WorkBuf + 60)) = 0;
            }
            answer = YesNo(25, 25, WorkBuf, 0, -1);
            if (answer <= 0) {
                delay(500);
                protocol = 0;
                do {
                    ((int (far *)())(*(long far *)(ComPort + 26)))(ComPort,
                        24);
                    delay(100);
                    protocol++;
                } while (protocol < 10);
                return;
            }
        }
        if (!upload && protocol >= 5) {
            fileName = (char far *)0L;
        }
        AutoTransfer(upload, protocol, mode, fileName);
    }
}
