#include <stdio.h>
#include <stdbool.h>
#include <string.h>
bool isAnagram(char* s, char* t) {

    if(strlen(s) != strlen(t)) {
        return false;
    }

    int frequency[26] = {0};

    for(int i = 0; s[i] != '\0'; i++) {
        frequency[s[i] - 'a']++;
        frequency[t[i] - 'a']--;
    }

    for(int i = 0; i < 26; i++) {
        if(frequency[i] != 0) return false;
    }


    return true;
};
int main() {
    char s[5] = "rat";
    char t[5] = "car";

    int result = isAnagram(s,t);
    printf("%d \n", result);
    int index = s[0] - 'a';
    printf("%d",index);
}
