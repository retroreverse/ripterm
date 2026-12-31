/* Confirmation dialog. */

extern char YesnoTxtYes[];
extern char YesnoTxtNo[];
extern int far Question();

int far YesNo(long title, long prompt, long help)
{
    int value;

    value = Question(title, prompt, YesnoTxtYes, YesnoTxtNo, 21, 49, help);
    if (value == (-1)) {
        return -1;
    } else {
        return !value;
    }
}
