//Create a PDA to accept the following language by final state.       L = { anbn: n ≥ 1 }	CO4

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) {
    if (top < MAX - 1) {
        stack[++top] = c;
    }
}

char pop() {
    if (top >= 0) {
        return stack[top--];
    }
    return '#'; // Indicates empty stack
}

int main() {
    char input[MAX];
    int i = 0;
    int len;
    int state = 0;

    printf("Enter the input string (only aⁿbⁿ): ");
    scanf("%s", input);
    len = strlen(input);

    while (i < len) {
        char current = input[i];

        if (state == 0) {
            if (current == 'a') {
                push('a');
            } else if (current == 'b') {
                if (top == -1) {
                    printf("Rejected the string\n");
                    return 0;
                }
                pop();
                state = 1; // transition to 'b' consuming phase
            } else {
                printf("Rejected the string\n");
                return 0;
            }
        } else if (state == 1) {
            if (current == 'b') {
                if (pop() != 'a') {
                    printf("Rejected the string\n");
                    return 0;
                }
            } else {
                printf("Rejected the string\n");
                return 0;
            }
        }

        i++;
    }

    if (top == -1 && state == 1) {
        printf("Accepted the string\n");
    } else {
        printf("Rejected the string\n");
    }

    return 0;
}
