#include<stdio.h>
#include<string.h>

void customerinfo(char customername[], char cnic[]);
void displayinventory(int productcode[], int quantity[], float price[], int count);
void cart(int productcode[], int quantity[], float price[], int cartcode[], int cartquantity[], int *cartcount);
void buy(int productcode[], int quantity[], float price[], int count);
void displaybill(int cartcode[], int cartquantity[], float price[], int cartcount);
void invoice(char name[], char cnic[], int cartcode[], int cartquantity[], float price[], int cartcount);

int main(){
	int productcode[4] = {1,2,3,4};
	int quantity[4] = {50,10,20,8};
	float price[4] = {100,200,300,150};
	int count = 4;
	char customername[50];
	char cnic[30];
	int cartcode[5];
	int cartquantity[5];
	int cartcount = 0;
	int choice;
	
	do{
		printf("      WELCOME TO SUPERMARKET      \n");
		printf("1.Customer Info\n2.Display Inventory\n3.Add Items To Cart");
		printf("\n4.Display Bill\n5.Show Invoice\n6.Buy Directly\n7.Exit\n");
		printf("Enter Choice: ");
		scanf("%d",&choice);
		
		switch(choice){
			case 1: customerinfo(customername, cnic); break;
			case 2: displayinventory(productcode, quantity, price, count); break;
			case 3: cart(productcode, quantity, price, cartcode, cartquantity, &cartcount); break;
			case 4: displaybill(cartcode, cartquantity, price, cartcount); break;
			case 5: invoice(customername, cnic, cartcode, cartquantity, price, cartcount); break;
			case 6: buy(productcode, quantity, price, count); break;
			case 7: printf("Thanks for visiting, Exiting...\n"); break;
			default: printf("Invalid Choice! Try Again.\n");
		}
	}while(choice != 7);
	
	return 0;
}

void customerinfo(char customername[], char cnic[]){
    printf("\n   Enter Customer Information   \n");
    printf("Enter Name: ");
    scanf(" %[^\n]", customername); // now reads full name with spaces
    printf("Enter CNIC: ");
    scanf("%s", cnic);
    printf("Customer Info Saved!\n\n");
}

void displayinventory(int productcode[], int quantity[], float price[], int count){
    int i;
    printf("\n--- INVENTORY ---\n");
    printf("Code\tPrice\tQuantity\n");
    for(i=0; i<count; i++){
        printf("%d\t%.2f\t%d\n", productcode[i], price[i], quantity[i]);
    }
    printf("\n");
}

void cart(int productcode[], int quantity[], float price[], int cartcode[], int cartquantity[], int *cartcount){
	int enteredcode, productquantity, i, found, more;
	
	do{
		printf("\nEnter product code to add: ");
		scanf("%d", &enteredcode);
		found = 0;
		
		for(i=0; i<4; i++){
			if(productcode[i] == enteredcode){
				found = 1;
				printf("Enter quantity: ");
				scanf("%d", &productquantity);
				
				if(productquantity <= quantity[i]){
					cartcode[*cartcount] = enteredcode;
					cartquantity[*cartcount] = productquantity;
					quantity[i] = quantity[i] - productquantity;
					(*cartcount)++;
					printf("Item added to cart.\n");
				}else{
					printf("Not enough stock!\n");
				}
				break;
			}
		}
		if(found == 0){
			printf("Invalid product code!\n");
		}
		printf("Add more? (1.Yes / 0.No): ");
		scanf("%d", &more);
	}while(more == 1);
}

void buy(int productcode[], int quantity[], float price[], int count){
	int enteredcode, productquantity, i, found, more;
	float total = 0;
	char promo[20];
	
	printf("\n--- BUY DIRECTLY ---\n");
	
	do{
		printf("Enter product code: ");
		scanf("%d", &enteredcode);
		found = 0;
		
		for(i=0; i<count; i++){
			if(productcode[i] == enteredcode){
				found = 1;
				printf("Enter quantity: ");
				scanf("%d", &productquantity);
				
				if(productquantity <= quantity[i]){
					float subtotal = productquantity * price[i];
					printf("Subtotal for this item = %.2f\n", subtotal);
					total = total + subtotal;
					quantity[i] -= productquantity;
				}else{
					printf("Not enough stock!\n");
				}
				break;
			}
		}
		if(found == 0){
			printf("Invalid product code!\n");
		}
		printf("Buy more? (1.Yes / 0.No): ");
		scanf("%d", &more);
	}while(more == 1);
	
	printf("Total Bill = %.2f\n", total);
	printf("Enter promo code if you have one: ");
	scanf("%s", promo);
	
	if(strcmp(promo,"Eid2025")==0){
		float discount = total * 0.25;
		total = total - discount;
		printf("Promo code applied! 25%% discount = %.2f\n", discount);
	}
	else{
		printf("No valid promo code applied.\n");
	}
	
	printf("Final Bill = %.2f\n\n", total);
}

void displaybill(int cartcode[], int cartquantity[], float price[], int cartcount){
	float total = 0;
	int i;
	char promo[20];
	printf("\n--- BILL ---\n");
	printf("Code\tQty\tPrice\tTotal\n");
	for(i=0; i<cartcount; i++){
		int enteredcode = cartcode[i];
		float itemtotal = price[enteredcode - 1] * cartquantity[i];
		printf("%d\t%d\t%.2f\t%.2f\n", enteredcode, cartquantity[i], price[enteredcode - 1], itemtotal);
		total += itemtotal;
	}
	printf("Total Bill = %.2f\n", total);
	
	printf("Enter promo code if you have one: ");
	scanf("%s", promo);
	
	if(strcmp(promo,"Eid2025")==0){
		float discount = total * 0.25;
		total = total - discount;
		printf("Promo code applied! 25%% discount = %.2f\n", discount);
	}
	else{
		printf("No valid promo code applied.\n");
	}
	
	printf("Final Bill = %.2f\n\n", total);
}

void invoice(char name[], char cnic[], int cartcode[], int cartquantity[], float price[], int cartcount){
	float total = 0;
	int i;
	char promo[20];
	printf("\n--- INVOICE ---\n");
	printf("Customer Name: %s\n", name);
	printf("CNIC: %s\n", cnic);
	printf("Code\tQty\tPrice\tTotal\n");
	for(i=0; i<cartcount; i++){
		int enteredcode = cartcode[i];
		float itemtotal = price[enteredcode - 1] * cartquantity[i];
		printf("%d\t%d\t%.2f\t%.2f\n", enteredcode, cartquantity[i], price[enteredcode - 1], itemtotal);
		total = total + itemtotal;
	}
	printf("Grand Total = %.2f\n", total);
	
	printf("Enter promo code if you have one: ");
	scanf("%s", promo);
	
	if(strcmp(promo,"Eid2025")==0){
		float discount = total * 0.25;
		total = total - discount;
		printf("Promo code applied! 25%% discount = %.2f\n", discount);
	}
	else{
		printf("No valid promo code applied.\n");
	}
	
	printf("Final Amount = %.2f\n", total);
	printf("Thank you for shopping!\n\n");
}

