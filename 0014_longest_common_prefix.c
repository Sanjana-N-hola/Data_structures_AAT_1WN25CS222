// LeetCode 14. Longest Common Prefix
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* longestCommonPrefix(char** strs, int strsSize) {
    if (strsSize == 0) {
        char *empty = malloc(1);
        empty[0] = '\0';
        return empty;
    }

    int len = strlen(strs[0]);
    char *result = malloc(len + 1);
    int i, j;

    for (i = 0; i < len; i++) {
        for (j = 1; j < strsSize; j++) {
            if (strs[j][i] == '\0' || strs[j][i] != strs[0][i]) {
                result[i] = '\0';
                return result;
            }
        }
        result[i] = strs[0][i];
    }

    result[i] = '\0';
    return result;
}

int main(void) {
    char *strs[] = {"flower", "flow", "flight"};
    char *res = longestCommonPrefix(strs, 3);
    printf("Longest common prefix: \"%s\"\n", res);  // fl
    free(res);
    return 0;
}
