#include <stdlib.h>
#include <stdio.h>

void truncate_string(char* string){
    string[strlen(string)-1] = '\0';
}

int process(char* line, int dial) {
    printf("The dial is rotated %s", line);

    int direction = line[0] == 'L' ? -1 : 0;
    if (direction == 0) {
        if (line[0] == 'R') {
            direction = 1;
        } else {
            printf("Error reading direction from Input '%s'", line);
            exit(1);
        }
    }

    line++;
    int units = atoi(line);
    dial += direction * units;
    if (dial < 0) {
        dial += 100;
    }
    dial %= 100;

    printf(" to point at %d.\n", dial);
    return dial;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[255];

    file = fopen("input.txt", "r");

    if(file == NULL)
        return 1;

    // SOLUTION START
    int password = 0;
    int dial = 50;
    printf("The dial starts by pointing at %d.\n", dial);
    while(fgets(buffer, 255, file)){
        truncate_string(buffer);
        dial = process(buffer, dial);
        if (dial == 0) {
            password++;
        }
    }
    printf("Password: %d\n", password);
    // SOLUTION END

    fclose(file);
    return 0;
}