/* Save the topic name and screen bounds for a help link. */

#include <string.h>

typedef struct {
    char *name;  /* Name string */
    int topic;  /* Topic */
    int left, top, right, bottom;  /* Left, Top, Right, Bottom */
} Link;

extern Link *HelpLinks;  /* Help links shared across routines */
extern int LinkCount;  /* Link count shared across routines */
extern void KeyClick(void);
extern char *GetMemory(unsigned);
extern int textwidth(char *), textheight(char *);

/* Save the topic name and screen bounds for a help link. Calls KeyClick and GetMemory. */
int AddLink(char *name, int topic, int x, int y)
{
    if (LinkCount >= 50) {
        KeyClick();
        return -1;
    }
    if (!(HelpLinks[LinkCount].name = GetMemory(strlen(name) + 1))) {
        KeyClick();
        return -1;
    }
    strcpy(HelpLinks[LinkCount].name, name);
    strupr(HelpLinks[LinkCount].name);
    HelpLinks[LinkCount].topic = topic;
    HelpLinks[LinkCount].left = x;
    HelpLinks[LinkCount].top = y - textheight(name);
    HelpLinks[LinkCount].right = x + textwidth(name);
    HelpLinks[LinkCount].bottom = y;
    return LinkCount++;
}
