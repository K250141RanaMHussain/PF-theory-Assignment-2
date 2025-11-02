#include<stdio.h>
#define maxSize 5
int stack[maxSize];
void push();
void pop();
void peek();
void display();

int top=-1;

int main(){
int choice=0;

while (choice != 5)
{
    printf("\n--- Stack Operators ---\n");
    printf("1. PUSH\n");
    printf("2. POP\n");
    printf("3. PEAK\n");
    printf("4. DISPLAY\n");
    printf("5. EXIT\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    switch (choice)
    {
    case 1:
        push();
        break;
    
    case 2:
        pop();
        break;

    case 3:
        peek();
        break;

    case 4:
        display();
        break;

    case 5:
        printf("Program Exited");
        break;
    
    default:
    printf("Invalid choice");
        break;
    }
}

    return 0;
}

void push(){
    int value;
    if (top==maxSize-1)
    {
        printf("Stack Overflow!\n");
    }else
    {
        printf("Enter value to push: ");
        scanf("%d", &value);
        top++;
        stack[top] = value;
        printf("%d pushed onto stack.\n", value);
    }
    
    
}
void pop(){
    if (top == -1)
    {
        printf("Stack Underflow!\n");
    }else
    {
        printf("%d popped from stack.\n", stack[top]);
        top--;
    }
     
}
void peek(){
    if (top==-1)
    {
        printf("Stack is empty\n");
    }else{
        printf("%d\n", stack[top]);
    }
    
}
void display(){
    if (top==-1)
    {
        printf("Stack is empty\n");
    }else{
        for ( int i = top; i >= 0; i--)
        {
            printf("%d\n", stack[i]);
        }
        
    }
}