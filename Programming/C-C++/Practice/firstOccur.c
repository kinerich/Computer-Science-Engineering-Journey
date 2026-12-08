#include <stdio.h>
#include <string.h>

int strStr(char* haystack, char* needle) {
    int size = strlen(needle);
    char temp[size];
    char cleaner[size];
    int j = 0;
    for(int i = 0; i <= strlen(haystack) - strlen(needle); i++) {
        if(strncmp(&haystack[i], needle , strlen(needle)) == 0) {
            return i;
        }
    }
    return -1;


}

int main() {
    char haystack[10] = "sadbutsad";
    char needle[4] = "sad";


   int ans = strStr(haystack, needle);

   printf("%d", ans);
}
