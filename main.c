// README
// This only works on Linux, edit or comment out line 103 for use on other operating systems.
// This is set up for 4-option multiple choice tests. Edit line 15 to change the amount of options.
// This program does not save your test until you've filled out the amount of questions that you specified are in the test. Act accordingly.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_TEXT 256

typedef struct {
    char question[MAX_TEXT];
    char options[4][MAX_TEXT];
    int correctOption; // 1-4
} Question;

void createTest();
void takeTest();

int main() {
    int choice;

    while (1) {
        printf("\n=== Practice Test Creator ===\n");
        printf("1. Create a new test\n");
        printf("2. Take a test\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:
                createTest();
                break;
            case 2:
                takeTest();
                break;
            case 3:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void createTest() {
    Question questions[MAX_QUESTIONS];
    int n, i, j;
    char filename[64];

    printf("Enter filename to save test (e.g. test1.txt): ");
    scanf("%63s", filename);
    getchar();

    printf("How many questions? ");
    scanf("%d", &n);
    getchar();

    for (i = 0; i < n; i++) {
        printf("\nQuestion %d:\n", i + 1);
        printf("Enter the question: ");
        fgets(questions[i].question, MAX_TEXT, stdin);
        questions[i].question[strcspn(questions[i].question, "\n")] = '\0';

        for (j = 0; j < 4; j++) {
            printf("Option %d: ", j + 1);
            fgets(questions[i].options[j], MAX_TEXT, stdin);
            questions[i].options[j][strcspn(questions[i].options[j], "\n")] = '\0';
        }

        printf("Enter correct option (1-4): ");
        scanf("%d", &questions[i].correctOption);
        getchar();
    }

    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error creating file.\n");
        return;
    }

    fprintf(fp, "%d\n", n);
    for (i = 0; i < n; i++) {
        fprintf(fp, "%s\n", questions[i].question);
        for (j = 0; j < 4; j++)
            fprintf(fp, "%s\n", questions[i].options[j]);
        fprintf(fp, "%d\n", questions[i].correctOption);
    }

    fclose(fp);
    printf("\nTest saved to %s successfully!\n", filename);
}

void takeTest() {
    Question questions[MAX_QUESTIONS];
    int n, i, j, score = 0, answer;
    char filename[64];

	system("ls | grep txt");
    printf("Enter test filename to load: ");
    scanf("%63s", filename);
    getchar();

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: could not open %s\n", filename);
        return;
    }

    fscanf(fp, "%d\n", &n);
    for (i = 0; i < n; i++) {
        fgets(questions[i].question, MAX_TEXT, fp);
        questions[i].question[strcspn(questions[i].question, "\n")] = '\0';
        for (j = 0; j < 4; j++) {
            fgets(questions[i].options[j], MAX_TEXT, fp);
            questions[i].options[j][strcspn(questions[i].options[j], "\n")] = '\0';
        }
        fscanf(fp, "%d\n", &questions[i].correctOption);
    }
    fclose(fp);

    printf("\n=== Start Test ===\n");
    for (i = 0; i < n; i++) {
        printf("\nQ%d: %s\n", i + 1, questions[i].question);
        for (j = 0; j < 4; j++) {
            printf("  %d) %s\n", j + 1, questions[i].options[j]);
        }

        printf("Your answer: ");
        scanf("%d", &answer);

        if (answer == questions[i].correctOption)
            score++;
    }

    printf("\n=== Test Complete ===\n");
    printf("Score: %d / %d (%.1f%%)\n", score, n, (score * 100.0) / n);
}

