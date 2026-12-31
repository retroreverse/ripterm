/* Percentage calculation. */

/* Determine the percent. Called by ProgressBar. */
long far Percent(long part, long total)
{
    return ((100L * part) / total);
}
