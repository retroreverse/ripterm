/* Order macros by key and then by text. */

#include <string.h>

typedef struct {
    unsigned long key;  /* Key code */
    char far *text;  /* Text buffer */
} Macro;

/* Order macros by key and then by text. Calls strcmp. */
int far SameMacro(Macro far *left, Macro far *right)
{
    if (!left && !right)
        return 0;
    if (!left)
        return -1;
    if (!right)
        return 1;
    if (left->key < right->key)
        return -1;
    if (left->key > right->key)
        return 1;
    if (!left->text && !right->text)
        return 0;
    if (!left->text)
        return -1;
    if (!right->text)
        return 1;
    return strcmp(left->text, right->text);
}
