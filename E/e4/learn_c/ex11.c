#include <stdio.h>

int main(int argc, char *argv[])
{
    // go through each string in argv

    int i = argc - 1;
    while(i >= 0) {
        printf("arg %d: %s\n", i, argv[i]);
        i--;
    }

    // let's make our own array of strings
    char *states[] = {
        "California", "Oregon",
        "Washington", "Texas"
    };

    int num_states = 4;
    i = num_states - 1;  // watch for this
    while(i >= 0) {
        printf("state %d: %s\n", i, states[i]);
        i--;
    }
    i = num_states - 1;
    while (i >= 0 && i <= argc - 1) {
        if (i == 1) {
            break;
        }
        printf("copying %s to %s\n", argv[i], states[i]);
        states[i] = argv[i];
        i--;
    }

    return 0;
}