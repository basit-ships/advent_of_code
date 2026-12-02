//Question One and Two ( > )

#include <stdio.h>

typedef struct {
    int id;
    int count;
} Entry;


int main () {
    FILE *pFile = fopen("C:\\Users\\USER\\Desktop\\AoC_Inputs\\example-day01.txt", "r");
    int buffer[4092] = {0};
    int count = 0;
    Entry entries[sizeof(buffer) / sizeof(buffer[0])] = {0};
    if (pFile == NULL) {
        printf("Couldn't open file");
        return 1;
    }

    while (count < 4092 && fscanf(pFile, "%d", &buffer[count]) == 1) 
    {
        count++;
    }

    for (int i = 0; i < count; i++) {
        printf("%d ", buffer[i]);
    }

    printf("\ncount is %d\n", count);


    int entriesSize = 0;

    printf("\nentries size: %d\n", entriesSize);

    for (int i = 0; i < count; i++) {
        int found = 0;

        for (int j = 0; j < entriesSize; j++) {
            if (buffer[i] == entries[j].id) {
                entries[j].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            entries[entriesSize].id = buffer[i];
            entries[entriesSize].count = 1;
            entriesSize++;
        }
    }


    printf("\nnew size: %d\n", entriesSize);


    for (int i = 0; i < entriesSize; i++) {

        for (int j = i + 1; j < entriesSize; j++) {
            if (entries[i].count < entries[j].count) {
                Entry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }


    for (int i = 0; i < entriesSize; i++) {
        printf("{id: %d, count: %d}\n", entries[i].id, entries[i].count);
    }

    int result = 1;

    if (entriesSize < 3) {
        fprintf(stderr, "Need at least 3 unique IDs to calculate the result.\n");
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        
        result *= entries[i].id;
    }

    printf("Result: %d", result);

    fclose(pFile);
    
    return 0;
}


