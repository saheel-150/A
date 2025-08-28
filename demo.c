#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 1000

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int contains(const char *str, const char *substr) {
    return strstr(str, substr) != NULL;
}

void chatbot_response(const char *input) {
    if (contains(input, "hello") || contains(input, "hi")) {
        printf("Bot: Hello! How can I help you today?\n");
    } else if (contains(input, "bye") || contains(input, "goodbye")) {
        printf("Bot: Goodbye! Have a great day!\n");
    } else if (contains(input, "name")) {
        printf("Bot: My name is C-Bot. Nice to meet you!\n");
    } else {
        printf("Bot: I'm not sure how to respond to that. Can you try rephrasing?\n");
    }
}

int main() {
    char input[MAX_INPUT];
    
    printf("Bot: Hello! I'm a simple chatbot. Type 'bye' to exit.\n");
    
    while (1) {
        printf("You: ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline
        
        toLowerCase(input);
        
        if (strcmp(input, "bye") == 0) {
            printf("Bot: Goodbye!\n");
            break;
        }
        
        chatbot_response(input);
    }
    
    return 0;
}