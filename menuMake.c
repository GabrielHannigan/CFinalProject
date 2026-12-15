#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


int menuChoice(char *startPrompt, char **choices, int choiceCount){
	char buffer[500];
	
	printf("%s\n\n", startPrompt);
	
	while(1){
	
		for (int i = 0; i < choiceCount; i++);
			printf("\t%d. %s\n", i + 1, choices[i]);
		printf(":");
		fgets(buffer, sizeof(buffer), stdin);
		int c;
		while((c = getchar()) != '\n' && c != EOF){

		int userPick = atoi(buffer);
		if (userPick > 0 && userPick <= choiceCount){
			return userPick - 1;
			}
		int strLength = strlen(buffer);
		char *ptr = buffer + strLength - 1;
		while(isspace(*ptr)) ptr--;
	        *(ptr+1) = '\0';
		printf(" '%s' is an invalid option.\n\n", buffer);
		
		}
	}

}

int main(){
	char *options[3];
	options[0] = "Start";
	options[1] = "High Scores";
	options[2] = "Quit";
	int p = menuChoice("Pick an option:", options, 2);
	printf("User picked: %d\n", p);
	}
