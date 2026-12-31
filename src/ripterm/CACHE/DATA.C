/* Index page cache. */

int CacheError;  /* Used by CacheClose and CacheDone */
char CacheList[4] = {0};  /* Used by CacheDone and CacheNew */
char CacheFiles[4] = {0};  /* Used by CacheClose and CacheNew */
