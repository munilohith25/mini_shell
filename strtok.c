#include <stdio.h>
#include <string.h>

int main() {
    char str[] = "C,Embedded,Linux";
    char *token;
    token = strtok(str, ",");

        //rintf("%s\n", token);
    while (token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, ",");
    }

    printf("%s\n", str);
    return 0;
}
