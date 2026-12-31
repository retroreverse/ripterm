/* Send a YMODEM batch of files. */

#pragma option -a-

typedef struct {
    int (far *nextFile)(void far *ctx);  /* Next file callback */
    char pad1[8];  /* Layout padding */
    char fileName[128];  /* File name */
    long fileSize;  /* File size */
    long fileTime;  /* File time */
} BatchContext;

typedef struct {
    BatchContext far *ctx;  /* Ctx */
    char far *name;  /* Name string */
    long sent;  /* Sent */
    char pad1[4];  /* Layout padding */
    long total;  /* Running total */
    char pad2[12];  /* Layout padding */
    char far *buf;  /* Working buffer */
    void far *handle;  /* Resource handle */
    char pad3[8];  /* Layout padding */
    int status;  /* Operation status */
    int blockSize;  /* Block size */
    int lastErr;  /* Last error */
    int blockNum;  /* Block number */
    char pad4[4];  /* Layout padding */
    int totalErrs;  /* Total errs */
    int blockErrs;  /* Block errs */
    int pad4b;  /* Pad4b */
    char stripPath;  /* Strip path */
    char pad5[22];  /* Layout padding */
} XferState;

#pragma option -a.

extern char XyTxtNone[];  /* Display text for SendBatch */
extern char XyFmtStrippedNameS[];  /* Format template for ReceiveBatch */
extern char XyFmtSCLdLo0[];  /* Format template for SendBatch */

int far StartXfer(XferState far *state);
void far XferLog(XferState far *state, char far *fmt, ...);
void far EndXfer(XferState far *state);
char far * far BaseName(char far *path);
int far SendBlock(XferState far *state);
int far AwaitStart(XferState far *state);
int far AwaitAck(XferState far *state);
int far sprintf(char far *dst, const char far *fmt, ...);

/* Local call target for BCC. The object joiner resolves SendBlocks in its own module. */
void far SendBlocks(XferState far *state) {}

/* Send a YMODEM batch of files. Uses StartXfer and EndXfer. */
void far SendBatch(XferState far *state)
{
    XferState local;  /* Passed to StartXfer */
    char far *name;  /* Result from BaseName */
    int done;  /* Done */
    int i;

    local = *state;
    local.name = XyTxtNone;
    local.handle = 0;
    state->ctx = 0;
    if (!StartXfer(&local))
        done = 1;
    else
        done = 0;
    while (!done) {
        local.blockNum = 0;
        local.sent = 0;
        local.blockSize = 128;
        for (i = 0; i < 128; i++)
            local.buf[i] = 0;
        if (!AwaitStart(&local))
            break;
        if (!local.ctx->nextFile(local.ctx)) {
            done = 1;
        } else {
            state->name = local.ctx->fileName;
            state->total = local.ctx->fileSize;
            if (local.stripPath) {
                name = BaseName(state->name);
                XferLog(&local, XyFmtStrippedNameS, name);
            } else {
                name = state->name;
            }
            sprintf(local.buf, XyFmtSCLdLo0, name, 0, state->total,
                    local.ctx->fileTime);
        }
        local.blockErrs = 0;
        do {
            if (!SendBlock(&local))
                local.blockErrs++;
            if (AwaitAck(&local))
                break;
            local.blockErrs++;
            local.totalErrs++;
        } while (local.blockErrs < 10);
        if (local.blockErrs >= 10) {
            local.status = -610;
            break;
        }
        if (!done) {
            SendBlocks(state);
            if (state->status != 0)
                break;
        }
    }
    EndXfer(&local);
    if (local.status != 0)
        state->status = local.status;
}
