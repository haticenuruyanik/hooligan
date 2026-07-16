#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEAMS 20

typedef struct {
	char name[21];
	int played;
	int won;
	int drawn;
	int lost;
	int goal_for;
	int goals_against;
	int points;
}Team; // teamin genel yapisi

typedef struct {
	char home[21];
	char away[21];
	int home_goals;
	int away_goals;
} Fixture;

Team teams[MAX_TEAMS];
int team_count = 0;
Fixture fixtures[100]; 
int fixture_count = 0; 

void loadFixtures(){
	FILE *f = fopen ("fixtures.txt" , "r");
	if(!f) {
		printf("No fixtures file found.\n");
		return;
	}
	
	char line[100];
	while (fgets(line, sizeof(line) ,f)){
		sscanf(line , "%[^;];%[^;];%d;%d" , 
		fixtures[fixture_count].home , 
		fixtures[fixture_count].away , 
		&fixtures[fixture_count].home_goals , 
		&fixtures[fixture_count].away_goals);
	fixture_count++;
	}
	
	fclose(f);
	printf("Fixtures loaded. Total : %d matches.\n" , fixture_count);
}
void addTeam(){
	if (team_count >= MAX_TEAMS) {
        printf("Maximum team limit reached!\n");
    	} else {
    	printf("Team name (max 20 characters): ");
    	fgets(teams[team_count].name, 21, stdin);
    
    	int len = strlen(teams[team_count].name);
    	if (len > 0 && teams[team_count].name[len-1] == '\n') { // son karater \n ise 20den kisa devam et 
        teams[team_count].name[len-1] = 0;  
    	} else {
        	while(getchar() != '\n');  // 20 karater doldu ama enterlamadi, buffer temizle
        	printf("Name too long! Max 20 characters.\n");
       		return; 
    	}
    			
    	team_count++;
    	printf("Team added!\n");
		}
}

void showStandings(){printf("\n%-20s %3s %3s %3s %3s %3s\n" , 
		"TEAM" , "P" , "W" , "D" , "L" , "PTS");
		printf("------------------------------\n");
		
		for(int i = 0 ; i<team_count ; i++){
			printf("%-20s %3d %3d %3d %3d %3d \n" , 
			teams[i].name,
			teams[i].played,
			teams[i].won,
			teams[i].drawn,
			teams[i].lost,
			teams[i].points);
		}}

int main(){
	int choice;
	char input[10];
	
	loadFixtures();
	
	while(1) {
	printf("---LEAGUE MANAGEMENT SYSTEM---\n");
	printf("1.Add Team\n");
	printf("2.Show Standings\n");
	printf("3.Exit\n");
	printf("4.Enter match result\n");
	printf("Choice: ");
	fgets(input, 10, stdin); //string oku
	choice = atoi(input); // sayiya donustur (atoi = ascii to int)
	 
	if (choice == 1){
		addTeam();

	}else if (choice == 2){
		showStandings();
	}else if(choice == 3){
		printf("Exiting..\n");
		break;
	}else{
		printf("Invalid choice!\n");
	}
}
	
	return 0 ;
}
