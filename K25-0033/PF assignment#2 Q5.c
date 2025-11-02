#include<stdio.h>
#include<string.h>

void encodemessage(char message[]);
void decodemessage(char message[]);

int main(){
	char message[200];
	int choice;
	
	do{
		printf("      TCS MESSAGE SYSTEM      \n");
		printf("1.Encode Message\n2.Decode Message\n3.Exit\n");
		printf("Enter choice: ");
		scanf("%d",&choice);
		getchar();
		
		switch(choice){
			case 1:
				printf("Enter message to encode: ");
				gets(message);
				encodemessage(message);
				break;
			case 2:
				printf("Enter message to decode: ");
				gets(message);
				decodemessage(message);
				break;
			case 3:
				printf("Exiting program...\n");
				break;
			default:
				printf("Invalid choice! Try again.\n");
		}
	}while(choice != 3);
	
	return 0;
}

void encodemessage(char message[]){
	int i;
	int len = strlen(message);
	
	for(i=0;i<len/2;i++){
		char temp = message[i];
		message[i] = message[len-i-1];
		message[len-i-1] = temp;
	}
	
	for(i=0;i<len;i++){
		message[i] = message[i] ^ (1<<1);
		message[i] = message[i] ^ (1<<4);
	}
	
	printf("Encoded Message: %s\n", message);
}

void decodemessage(char message[]){
	int i;
	int len = strlen(message);
	
	for(i=0;i<len;i++){
		message[i] = message[i] ^ (1<<1);
		message[i] = message[i] ^ (1<<4);
	}
	
	for(i=0;i<len/2;i++){
		char temp = message[i];
		message[i] = message[len-i-1];
		message[len-i-1] = temp;
	}
	
	printf("Decoded Message: %s\n", message);
}

