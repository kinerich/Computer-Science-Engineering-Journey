#include <stdio.h>
#include <stdlib.h>
void createfile(FILE *file, const char *text) {
    file = fopen("file.txt", "w");
    if(file == NULL) {
        perror("file writing unsuccessful");
        return;
    }

    fprintf(file, "%s", text);
    fclose(file);

}

void readFile(FILE *file) {
    file = fopen("file.txt", "r");

    if(file == NULL) {
        perror("Error \n");
        return;
    }

    int characters;

    while ((characters = fgetc(file)) != EOF) {
        putchar(characters);
    }

    printf("\n");

    fclose(file);
}

void scanfile(FILE *file) {
    file = fopen("file.txt", "r");

    if(file == NULL) {
        perror("unsuccessful\n");
        return;
    }

    char name[64];
    int age;
    float gwa;
    fscanf(file, "%s %d %f", name, &age, &gwa);
    printf("name -> %s\n age -> %d\n gwa -> %.2f\n",name, age, gwa);
    fclose(file);
}
int main() {  
    FILE *example;
    createfile(example,"Kine 18 1.25");
    readFile(example);
    scanfile(example);
    return 0;
}
