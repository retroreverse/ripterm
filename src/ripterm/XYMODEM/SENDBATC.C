/* Send a YMODEM batch of files. */

#pragma option -a-

typedef struct {
    int (far *nextFile)(void far *ctx);
    char pad1[8];
    char fileName[0x80];
    long fileSize;
    long fileTime;
} BatchContext;

typedef struct {
    BatchContext far *ctx;
    char far *name;
    long sent;
    char pad1[4];
    long total;
    char pad2[0x0c];
    char far *buf;
    void far *handle;
    char pad3[8];
    int status;
    int blockSize;
    int lastErr;
    int blockNum;
    char pad4[4];
    int totalErrs;
    int blockErrs;
    int pad4b;
    char stripPath;
    char pad5[0x16];
} XferState;

#pragma option -a.

extern char XyTxtNone[];
extern char XyFmtStrippedNameS[];
extern char XyFmtSCLdLo0[];

int far StartXfer(XferState far *state);
void far XferLog(XferState far *state, char far *fmt, ...);
void far EndXfer(XferState far *state);
char far * far BaseName(char far *path);
int far SendBlock(XferState far *state);
int far AwaitStart(XferState far *state);
int far AwaitAck(XferState far *state);
int far sprintf(char far *dst, const char far *fmt, ...);

void far SendBlocks(XferState far *state) {}

void far SendBatch(XferState far *state)
{
    XferState local;
    char far *name;
    int done;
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
