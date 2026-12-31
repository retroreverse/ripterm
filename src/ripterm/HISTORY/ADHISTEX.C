/* Append a character to the last line of scrollback. */

extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
#include <alloc.h>
#include <dos.h>

typedef struct {
    int size, used;
    char *text;
} Line;

typedef struct {
    void *next, *prev;
    Line *line;
} Entry;

extern Entry *HistoryTail;
extern unsigned HistoryTailSeg, HistoryList, HistoryCountHi;
extern void HistorySize(long);

int NewHistoryLine(void) { }
char *GetMemory(unsigned size) { }
void DropHistory(int count) { }

int AddHistoryText(char ch)
{
    Line *line;
    char last[2];
    char *text;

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
