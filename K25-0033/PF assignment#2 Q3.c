#include<stdio.h>

void updatestatus(int grid[3][3], int rows, int cols);
void querystatus(int grid[3][3], int rows, int cols);
void diagnostics(int grid[3][3], int rows, int cols);

int main(){
	int grid[3][3] = {0};
	int choice;
	
	do{
		printf("      IESCO POWER GRID SYSTEM      \n");
		printf("1.Update Sector Status\n2.Query Sector Status\n3.Run System Diagnostic\n4.Exit\n");
		printf("Enter choice: ");
		scanf("%d", &choice);
		
		switch(choice){
			case 1: updatestatus(grid,3,3); break;
			case 2: querystatus(grid,3,3); break;
			case 3: diagnostics(grid,3,3); break;
			case 4: printf("Exiting...\n"); break;
			default: printf("Invalid choice! Try again.\n");
		}
	}while(choice != 4);
	
	return 0;
}

void updatestatus(int grid[3][3], int rows, int cols){
	int row,col,flag,action;
	printf("Enter row and column (0-2): ");
	scanf("%d%d",&row,&col);
	if(row<0 || row>=rows || col<0 || col>=cols){
		printf("Invalid coordinates!\n");
		return;
	}
	printf("1.Power  2.Overload  3.Maintenance\n");
	printf("Enter which status to update: ");
	scanf("%d",&flag);
	printf("1.Set  0.Clear: ");
	scanf("%d",&action);
	
	int mask = 1<<(flag-1);
	if(action==1)
		grid[row][col] |= mask;
	else
		grid[row][col] &= ~mask;
	
	printf("Status updated for sector (%d,%d)\n",row,col);
}

void querystatus(int grid[3][3], int rows, int cols){
	int row,col;
	printf("Enter row and column (0-2): ");
	scanf("%d%d",&row,&col);
	if(row<0 || row>=rows || col<0 || col>=cols){
		printf("Invalid coordinates!\n");
		return;
	}
	int value = grid[row][col];
	printf("Sector (%d,%d) Status:\n",row,col);
	if(value & 1) printf("Power: ON\n"); else printf("Power: OFF\n");
	if(value & 2) printf("Overload: YES\n"); else printf("Overload: NO\n");
	if(value & 4) printf("Maintenance: REQUIRED\n"); else printf("Maintenance: NOT REQUIRED\n");
}

void diagnostics(int grid[3][3], int rows, int cols){
	int i,j,overload=0,maint=0;
	for(i=0;i<rows;i++){
		for(j=0;j<cols;j++){
			if(grid[i][j] & 2)
				overload++;
			if(grid[i][j] & 4)
				maint++;
		}
	}
	printf("Total overloaded sectors: %d\n",overload);
	printf("Total sectors needing maintenance: %d\n",maint);
}

