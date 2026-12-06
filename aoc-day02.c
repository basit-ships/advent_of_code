#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char name;
    int value;
}Color;

char* rearrangeString (char *newStr, char str[], Color *colors);
void updadteColorValues (Color *colors, char starter);

int main () {

    //open file
    FILE *pFile = fopen("C:\\Users\\USER\\Desktop\\AoC_Inputs\\inputs\\day02.txt", "r");

    if (pFile == NULL) {
        printf("Couldn't open file");
        return 1;
    }

    //check file byte size
    fseek(pFile, 0, SEEK_END);
    long length = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);

    printf("size of file %ld\n", length);

    //allocate memory
    char *str = malloc(length + 1);
    if (!str) {
        fclose(pFile);
        return 1;
    }

    //read from file into allocated memory
    size_t file_read = fread(str, sizeof(char), length, pFile);
    str[file_read] = '\0';
    fclose(pFile);

    //cleaning up
    while (file_read > 0 && (str[file_read - 1] == '\n' || str[file_read - 1] == '\r')) {
        str[--file_read] = '\0';
    }




    // for (int i = 0; i < length; i++) {
    //     printf("%c", str[i]);
    // }

    // char str[] = "roygbvroygbvroygbv";
    // int length = strlen(str);
    char newStr[length + 1];


    int distance = 0;
    Color colors[] = {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

    Color orgColors[6];

    memcpy(orgColors, colors, sizeof orgColors);

    rearrangeString(newStr, str, orgColors);

    newStr[length] = '\0';


//    printf("Before distance %d\n", distance);

    
    for (int i = 0; i < strlen(newStr); i++) {
        for (int j = 0; j < 6; j++) {
            if (newStr[i] == colors[j].name) {
                printf("value %d", colors[j].value);
                distance += colors[j].value;
                break;
            }
        }
        printf("distance %d\n", distance);
        updadteColorValues(colors, newStr[i]);
        // for (int i = 0; i < 6; i++) {
        // printf("{%c, %d}\n", colors[i].name, colors[i].value);
        // }
    }

    // // updadteColorValues(colors, 'o');
    printf("Final answer is %d", distance);
   

    





    free(str);

    return 0;
}

char* rearrangeString (char *newStr, char str[], Color *colors) {
    int length = strlen(str);
    char longestDisChar = '\0';
    int longestDistance = 0;
    int index = 0;
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < length; j++) {
            // printf("string %s\n", str);
            // printf("longest distance %d\n", longestDistance);
            // printf("longest distance char %c\n", longestDisChar);
            for (int k = 0; k < 6; k++) {
                if (str[j] == colors[k].name) {
                    if (colors[k].value > longestDistance) {
                        longestDistance = colors[k].value;
                        longestDisChar = colors[k].name;
                        index = j;
                    }  
                }
            }
            
        }
        memmove(&str[index], &str[index + 1], strlen(str) - index);
        updadteColorValues(colors, longestDisChar);
        // printf("longest distance F %d\n", longestDistance);
        // printf("longest distance char F %c\n", longestDisChar);
        newStr[i] = longestDisChar;
        longestDistance = 0;
        longestDisChar = 0;
        index = 0;
        
    }
    // printf("New String: %s\n", newStr);
    return newStr;
}

void updadteColorValues (Color *colors, char starter) {
    char pattern[] = "roygbv";
    int startingPoint = 0;

    for (int i = 0; i < strlen(pattern); i++) {
        if (starter == pattern[i]) {
            startingPoint = i;
        }
    }

    for (int i = 0; i < strlen(pattern); i++) {
        int index = (startingPoint + i) % strlen(pattern);
        colors[i].name = pattern[index];
    }

}