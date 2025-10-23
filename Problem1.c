#include <stdio.h>
#include <stdlib.h>

void find_combinations(int score) {
    int count = 0;
    
    // Loop through all possible combinations of scoring plays
    for (int td_2pt = 0; td_2pt * 8 <= score; td_2pt++) {
        for (int td_fg = 0; td_fg * 7 <= score; td_fg++) {
            for (int td = 0; td * 6 <= score; td++) {
                for (int fg = 0; fg * 3 <= score; fg++) {
                    for (int safety = 0; safety * 2 <= score; safety++) {
                        int total = (td_2pt * 8) + (td_fg * 7) + (td * 6) + (fg * 3) + (safety * 2);
                        
                        if (total == score) {
                            printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n", 
                                   td_2pt, td_fg, td, fg, safety);
                            count++;
                        }
                    }
                }
            }
        }
    }
    
    if (count == 0) {
        printf("No possible combinations found for score %d\n", score);
    } else {
        printf("Total combinations: %d\n", count);
    }
}

int main() {
    int score;
    
    while (1) {
        printf("Enter the NFL score (Enter 1 to stop): ");
        
        // Check if input is valid integer
        if (scanf("%d", &score) != 1) {
            printf("Invalid input! Please enter a valid integer.\n");
            // Clear input buffer
            while (getchar() != '\n');
            continue;
        }
        
        // Check for termination condition
        if (score == 1) {
            printf("Program terminated.\n");
            break;
        }
        
        // Check for invalid score
        if (score < 0) {
            printf("Invalid score! Score cannot be negative.\n");
            continue;
        }
        
        if (score == 0) {
            printf("Possible combinations of scoring plays if a team's score is 0:\n");
            printf("0 TD + 2pt, 0 TD + FG, 0 TD, 0 3pt FG, 0 Safety\n");
            continue;
        }
        
        printf("Possible combinations of scoring plays if a team's score is %d:\n", score);
        find_combinations(score);
        printf("\n");
    }
    
    return 0;
}