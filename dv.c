#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int code[4];
int secret[4];
int rule[3];
int rule_count;
int points;
int tries;
int maxtries;
int stage;

char *virus_laugh[] = {
    "VIRUS: HAHA! You are not even a real hacker!",
    "VIRUS: Your brain is too small for this!",
    "VIRUS: What a loser! Try again, moron!",
    "VIRUS: You call this cracking? PATHETIC!",
    "VIRUS: My grandma could hack better!",
    "VIRUS: You are wasting your time, fool!",
    "VIRUS: Is that all you got? WEAK!",
    "VIRUS: Your skills are a joke! LAUGHABLE!",
    "VIRUS: Go back to playing solitaire!",
    "VIRUS: You will NEVER break my code!"
};

char *virus_angry[] = {
    "VIRUS: DAMN! You got lucky this time!",
    "VIRUS: SH*T! How did you do that?!",
    "VIRUS: CURSE YOU! You filthy hacker!",
    "VIRUS: BLAST! My protection is breached!",
    "VIRUS: HELL! You found my weak spot!",
    "VIRUS: RATS! I underestimated you!",
    "VIRUS: #@$%&! You will pay for this!",
    "VIRUS: IMPOSSIBLE! No one beats me!",
    "VIRUS: YOU BASTARD! My code is broken!",
    "VIRUS: I'LL GET YOU NEXT TIME! MARK MY WORDS!"
};

void rule1(int *c)
{
    int i;
    for(i = 0; i < 4; i++)
        c[i] = (c[i] + 1) % 10;
}

void rule2(int *c)
{
    int i;
    for(i = 0; i < 4; i++)
        c[i] = (c[i] + 9) % 10;
}

void rule3(int *c)
{
    int i;
    for(i = 0; i < 4; i++)
        c[i] = 9 - c[i];
}

void rule4(int *c)
{
    int i, t;
    for(i = 0; i < 3; i += 2) {
        t = c[i];
        c[i] = c[i + 1];
        c[i + 1] = t;
    }
}

void rule5(int *c)
{
    int i, t;
    t = c[0];
    for(i = 0; i < 3; i++)
        c[i] = c[i + 1];
    c[3] = t;
}

void rule6(int *c)
{
    int i, k;
    k = (stage % 9) + 1;
    for(i = 0; i < 4; i++)
        c[i] ^= k;
}

void rule7(int *c)
{
    int i, t;
    for(i = 0; i < 2; i++) {
        t = c[i];
        c[i] = c[3 - i];
        c[3 - i] = t;
    }
}

void rule8(int *c)
{
    int i;
    for(i = 0; i < 4; i++)
        c[i] = (c[i] * 2 + i) % 10;
}

void rule9(int *c)
{
    int i;
    for(i = 0; i < 4; i++)
        c[i] = (c[i] + i * 2) % 10;
}

void rule10(int *c)
{
    int i;
    for(i = 3; i >= 2; i--)
        c[i] = (c[i-1] + c[i-2]) % 10;
}

void (*rules[10])(int*) = {
    rule1, rule2, rule3, rule4, rule5,
    rule6, rule7, rule8, rule9, rule10
};

char *rule_names[10] = {
    "Add 1", "Subtract 1", "Flip", "Swap pairs", "Rotate",
    "XOR", "Mirror", "Math", "Position", "Fibonacci"
};

void make_code()
{
    int i;
    for(i = 0; i < 4; i++) {
        secret[i] = rand() % 10;
        code[i] = secret[i];
    }
}

void do_rule()
{
    int i, j;
    int temp[4];
    
    for(i = 0; i < 4; i++) {
        temp[i] = code[i];
    }
    
    for(j = 0; j < rule_count; j++) {
        rules[rule[j]](temp);
    }
    
    for(i = 0; i < 4; i++) {
        code[i] = temp[i];
        if(code[i] < 0) code[i] += 10;
        if(code[i] > 9) code[i] -= 10;
    }
}

void change_rule()
{
    int i;
    rule_count = 1;
    if(stage > 3) rule_count = 2;
    if(stage > 6) rule_count = 3;
    
    for(i = 0; i < rule_count; i++) {
        rule[i] = rand() % 10;
    }
}

void show_screen()
{
    int i, s;
    
    printf("\n========================================\n");
    printf("                           DIGITAL VIRUS\n");
    printf("========================================\n");
    printf("STAGE: %d | VIRUS CODE: [", stage);
    for(i = 0; i < 4; i++) {
        printf("%d", code[i]);
        if(i < 3) printf(" ");
    }
    printf("]\n");
    
    printf("TRIES: %d/%d  |  POINTS: %d\n", tries, maxtries, points);
    printf("SYSTEM: [");
    s = 100 - (tries * 100 / maxtries);
    for(i = 0; i < 10; i++) {
        if(i < s / 10) printf("#");
        else printf(".");
    }
    printf("] %d%%\n", s);
}

void start_game()
{
    printf("\nVIRUS ATTACK! PREDICT NEXT MUTATION.\n");
    printf("Watch virus changes and guess next code.\n");
    printf("Find pattern and enter next virus code.\n");
    printf("\nExample: 1234 -> 2345 -> 3456\n");
    printf("Pattern: +1 each time\n");
    printf("Next code will be: 4567\n");
    printf("\nPress ENTER to start...");
    getchar();
}

int test_code(int *in)
{
    int i;
    int next_code[4];
    
    for(i = 0; i < 4; i++) {
        next_code[i] = code[i];
    }
    
    do_rule();
    
    for(i = 0; i < 4; i++) {
        if(in[i] != code[i]) {
            return 0;
        }
    }
    return 1;
}

void show_help()
{
    int i;
    if(stage <= 3) {
        printf("\n[Pattern: ");
        for(i = 0; i < rule_count; i++) {
            printf("%s", rule_names[rule[i]]);
            if(i < rule_count - 1) printf(" + ");
        }
        printf("]\n");
    }
}

void make_harder()
{
    stage++;
    maxtries = 20 - (stage / 2);
    if(maxtries < 8) maxtries = 8;
    
    if(stage > 5 && rand() % 2 == 0) {
        change_rule();
    }
}

void play_game()
{
    int input[4];
    char buf[10];
    int i;
    int next_code[4];
    
    start_game();
    make_code();
    change_rule();
    
    while(1) {
        show_screen();
        
        if(tries > 0 && tries % 4 == 0) {
            show_help();
        }
        
        printf("\nEnter next virus code (4 digits): ");
        
        if(fgets(buf, 10, stdin)) {
            if(strlen(buf) == 3 && buf[0] == '4' && buf[1] == '2' && buf[2] == '\n') {
                printf("\n========================================\n");
                printf("*** VIRUS: UNBELIEVABLE! ***\n");
                printf("*** You found the answer to everything! ***\n");
                printf("*** Such wisdom... I am impressed! ***\n");
                printf("*** You are truly worthy of victory! ***\n");
                printf("*** But don't celebrate too long... ***\n");
                printf("*** I'll go haunt other humans now! ***\n");
                printf("*** MUAHAHAHAHA! ***\n");
                printf("========================================\n");
                printf("     SECRET VICTORY ACHIEVED!\n");
                printf("          FINAL SCORE: 999\n");
                printf("     (You cheated with ultimate knowledge)\n");
                printf("========================================\n");
                return;
            }
            
            if(strlen(buf) == 5) {
                for(i = 0; i < 4; i++) {
                    input[i] = buf[i] - '0';
                    if(input[i] < 0 || input[i] > 9) {
                        printf("Bad input! Use digits 0-9.\n");
                        break;
                    }
                }
                
                tries++;
                
                for(i = 0; i < 4; i++) {
                    next_code[i] = code[i];
                }
                do_rule();
                
                int correct = 1;
                for(i = 0; i < 4; i++) {
                    if(input[i] != code[i]) {
                        correct = 0;
                        break;
                    }
                }
                
                if(correct) {
                    points += 30;
                    printf("\n*** GOOD! %s ***\n", virus_angry[rand() % 10]);
                    printf("Virus damaged! +30 points\n");
                    
                    if(points >= 100) {
                        printf("\n========================================\n");
                        printf("     VIRUS BEATEN! SYSTEM CLEAN!\n");
                        printf("          SCORE: %d\n", points);
                        printf("          STAGE: %d\n", stage);
                        printf("========================================\n");
                        return;
                    }
                    
                    make_harder();
                    make_code();
                    change_rule();
                    tries = 0;
                    
                    printf("\n*** VIRUS NOW AT STAGE %d! ***\n", stage);
                    printf("Patterns get harder!\n");
                    
                } else {
                    printf("\n*** WRONG! %s ***\n", virus_laugh[rand() % 10]);
                    
                    printf("Virus changes: [");
                    for(i = 0; i < 4; i++) {
                        printf("%d", next_code[i]);
                        if(i < 3) printf(" ");
                    }
                    printf("] -> [");
                    for(i = 0; i < 4; i++) {
                        printf("%d", code[i]);
                        if(i < 3) printf(" ");
                    }
                    printf("]\n");
                    
                    if(rand() % (8 - stage/2) == 0) {
                        change_rule();
                        printf("Virus changes pattern!\n");
                    }
                    
                    if(tries >= maxtries) {
                        printf("\n========================================\n");
                        printf("   SYSTEM DEAD! VIRUS WINS!\n");
                        printf("          SCORE: %d\n", points);
                        printf("          STAGE: %d\n", stage);
                        printf("========================================\n");
                        return;
                    }
                }
            } else {
                printf("Need 4 digits exactly!\n");
            }
        }
    }
}

int main()
{
    char c;
    
    srand(time(NULL));
    
    while(1) {
        points = 0;
        tries = 0;
        stage = 1;
        maxtries = 20;
        
        play_game();
        
        printf("\nPlay again? (y/n): ");
        c = getchar();
        getchar();
        
        if(c != 'y' && c != 'Y') {
            break;
        }
    }
    
    printf("\nGame over. Thanks for playing!\n");
    return 0;
}