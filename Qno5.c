#include <stdio.h>
#include <string.h>
void encodeMessage(char message[]);
void decodeMessage(char message[]);
void reverseString(char str[]);

int main(){
    int choice = 0;
char message[100];

while (choice != 3)
{
    printf("\n--- TCS Command-Line Utility System ---\n");
    printf("1. Encode Message\n");
    printf("2. Decode Message\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    switch (choice)
    {
    case 1:
        printf("Enter a message to encode:");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        encodeMessage(message);
        break;

    case 2:
        printf("Enter a message to decode:");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        decodeMessage(message);
        break;

    case 3:
        printf("Program Exited\n");
        break;

    default:
        printf("Invalid choice\n");
    }
}
    return 0;
    
}

void reverseString(char str[]){
    int i, j;
    char temp;
    int len = strlen(str);

    for (i = 0, j = len - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}
void encodeMessage(char message[]){
    reverseString(message);
    for (int i = 0; message[i] != '\0'; i++){
        message[i] = message[i] ^ (1 << 1);  // toggle 2nd bit
        message[i] = message[i] ^ (1 << 4);  // toggle 5th bit
    }

    // Step 3: Print the encoded result
    printf("Encoded Message:%s\n", message);
}
void decodeMessage(char message[]){
// Step 1: Toggle 2nd and 5th bits of each character again
    for (int i = 0; message[i] != '\0'; i++){
        message[i] = message[i] ^ (1 << 1); 
        message[i] = message[i] ^ (1 << 4);  
    }
    reverseString(message);
    printf("Decoded Message:%s\n", message);
}