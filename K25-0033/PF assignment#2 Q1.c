#include<stdio.h>

void addbook(int isbns[],char titles[][50],float prices[],int quantity[],int *count);
void salesprocess(int isbns[], int quantity[], int count);
void stockreport(int isbns[], char titles[][50], int quantity[], int count);
 
int main(){
	int isbns[100];
	char titles[100][50];
	float prices[100];
	int quantity[100];
	int count = 0;
	int choice;
	do{ 
	printf("Enter Your Choice\n");
	printf("1. Addbook \n2.Process a Sale \n3.Low Stock Report \n4.Exit \nChoice: ");
	scanf("%d", &choice);
	switch(choice){
		case 1:
			addbook(isbns, titles, prices, quantity, &count);
			break;
		case 2:
			salesprocess(isbns, quantity, count);
			break;
		case 3:
			stockreport(isbns, titles, quantity, count);
			break;
		case 4:
			printf("Exited \n");
			break;
		default:
			printf("Invalid Choice! \n");
	}
	}while(choice !=4);
}

void addbook(int isbns[],char titles[][50],float prices[],int quantity[],int *count){
	if(*count<100){
		int isbn, i;
		printf("Enter ISBN: ");
		scanf("%d",&isbn);
		for(i=0;i<*count;i++){
			if(isbns[i]==isbn){
				printf("Book Already Exists\n");
				return;
			}
		}
		        isbns[*count] = isbn;
				printf("Enter Title: ");
				scanf(" %[^\n]", titles[*count]);
				printf("Enter Price: ");
				scanf("%f", &prices[*count]);
				printf("Enter Quantity: ");
				scanf("%d", &quantity[*count]);
				(*count)++;
				printf("Successfully Added Book of ISBN: %d\n", isbn);
		
	}else{
		printf("Limit Reached\n");
	}
}
void salesprocess(int isbns[], int quantity[], int count){
	int i, isbn, sold;
	int found = 0;
	printf("Enter isbn of the book sold: ");
	scanf("%d", &isbn);
	for(i=0; i<count; i++){
		if(isbns[i]==isbn){
			found =1;
			printf("Enter the amount sold\n");
			scanf("%d", &sold);
			if(sold>quantity[i]){
				printf("Not Enough Quantity: %d available only\n", quantity[i]);
			}else{
				quantity[i] -= sold;
				printf("Success! \nRemaining Quantity: %d\n", quantity[i]);		
			}
	    break;
		} 
		
	}
	if(!found){
		 printf("Book Not Found\n");
	}
	
}

void stockreport(int isbns[], char titles[][50], int quantity[], int count){
	int i, found = 0;
	for(i=0; i<count; i++){
		if(quantity[i]<5){
			printf("Low Stock\n Name: %s, ISBN: %d, Quantity: %d \n ", titles[i], isbns[i], quantity[i]);
			found =1;
		}
	}
	if(!found){
		printf("Fully Stocked");
	}
}
