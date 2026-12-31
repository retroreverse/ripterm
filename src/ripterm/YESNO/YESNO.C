/* Confirmation dialog. */

extern char YesnoTxtYes[];  /* Display text for YesNo */
extern char YesnoTxtNo[];  /* Display text for YesNo */
extern int far Question();

/* Determine the yes no. Calls Question. */
int far YesNo(long title, long prompt, long help)
{
    int value;  /* Result from Question */

    value = Question(title, prompt, YesnoTxtYes, YesnoTxtNo, 21, 49, help);
    if (value == (-1)) {
        return -1;
    } else {
        return !value;
    }
}
