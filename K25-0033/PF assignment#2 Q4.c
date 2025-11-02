#include<stdio.h>

void push(int stack[], int *top, int max);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main(){
	int stack[5];
	int top = -1;
	int choice;	
	do{
		printf("      STACK OPERATIONS      \n");
		printf("1.PUSH\n2.POP\n3.PEEK\n4.DISPLAY\n5.EXIT\n");
		printf("Enter choice: ");
		scanf("%d",&choice);
		
		switch(choice){
			case 1: push(stack,&top,5); break;
			case 2: pop(stack,&top); break;
			case 3: peek(stack,top); break;
			case 4: display(stack,top); break;
			case 5: printf("Exiting program...\n"); break;
			default: printf("Invalid choice! Try again.\n");
		}
	}while(choice != 5);
	return 0;
}

void push(int stack[], int *top, int max){
	int value;
	if(*top == max-1){
		printf("Stack Overflow!\n");
		return;
	}
	printf("Enter value to push: ");
	scanf("%d",&value);
	(*top)++;
	stack[*top] = value;
	printf("Value %d pushed.\n",value);
}

void pop(int stack[], int *top){
	if(*top == -1){
		printf("Stack Underflow!\n");
		return;
	}
	printf("Popped value: %d\n",stack[*top]);
	(*top)--;
}

void peek(int stack[], int top){
	if(top == -1){
		printf("Stack is empty.\n");
		return;
	}
	printf("Top value: %d\n",stack[top]);
}

void display(int stack[], int top){
	if(top == -1){
		printf("Stack is empty.\n");
		return;
	}
	printf("Stack elements:\n");
	int i;
	for(i=top; i>=0; i--){
		printf("%d\n",stack[i]);
	}
}

