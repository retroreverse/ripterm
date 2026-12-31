/* Append a character to the last line of scrollback. */

extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
#include <alloc.h>
#include <dos.h>

typedef struct {
    int size, used;  /* Storage size, Used */
    char *text;  /* Text buffer */
} Line;

typedef struct {
    void *next, *prev;  /* Link to the next entry, Link to the preceding entry */
    Line *line;  /* Current line */
} Entry;

extern Entry *HistoryTail;  /* History tail shared across routines */
extern unsigned HistoryTailSeg, HistoryList, HistoryCountHi;  /* Used together in AddHistoryText */
extern void HistorySize(long);

/* Local call target for BCC. The object joiner resolves NewHistoryLine in its own module. */
int NewHistoryLine(void) { }
/* Local call target for BCC. The object joiner resolves GetMemory in its own module. */
char *GetMemory(unsigned size) { }
/* Local call target for BCC. The object joiner resolves DropHistory in its own module. */
void DropHistory(int count) { }

/* Append a character to the last line of scrollback. Uses NewHistoryLine and DropHistory. */
int AddHistoryText(char ch)
{
    Line *line;  /* Current line */
    char last[2];  /* Last */
    char *text;  /* Result from GetMemory */

    if (!MK_FP(HistoryTailSeg, FP_OFF(HistoryTail)) && !NewHistoryLine())
        return 0;
    line = HistoryTail->line;
    if (line->used >= line->size - 1) {
        for (;;) {
            if ((text = GetMemory(line->size + 9)) != 0) {
                strcpy(text, line->text);
                if (line->text)
                    farfree(line->text);
                line->text = text;
                line->size += 8;
                last[0] = ch;
                last[1] = 0;
                strcat(text, last);
                line->used++;
                HistorySize(8L);
                return 1;
            }
            if (MK_FP(HistoryCountHi, HistoryList))
                DropHistory(1);
            else
                return 0;
        }
    }
    line->text[line->used++] = ch;
    line->text[line->used] = 0;
    return 1;
}
