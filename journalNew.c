#include <stdio.h>
#include <string.h>

#define ADD_STUDENT 0
#define PRINT_ALL_STUDENTS 1
#define FIND_TOP_STUDENT 2
#define EXIT 3

enum {name_length = 15, surname_length = 20, students_length = 5, assesments_length = 30};

struct Student {
    char name[name_length];
    char surname[surname_length];
    int class;
    int assesments[assesments_length];
    float average_score;
    int assesments_count;
};

void addStudent(struct Student *st, int* count, char* name, char* surname, int class, int* assesments, int assesments_count);
void printStudent(struct Student *st, int count);
float calculateAverage(struct Student *st, int count);
int findTopStudent(struct Student *st, int count);


int main() {
    struct Student students[students_length];
    int exit = 1;
    int count = 0;
    int userOperation = 0;

    char name[name_length];
    char surname[surname_length];
    int assesments[assesments_length];
    int assesments_count = 0;
    int class = 0;

    while (exit) {
        printf("Choose the operation\n0 - Add the new student\n1 - Print all students\n2 - Find top student\n3 - Exit\n");
        scanf("%d", &userOperation);
        printf("\n");

        switch(userOperation) {
            case ADD_STUDENT:
                printf("Enter the name, surname, class of student, separated by space\n");
                scanf("%s %s %d", name, surname, &class);
                printf("Enter the count of assesments: ");
                scanf("%d", &assesments_count);
                printf("Enter the assesments of student: ");
                for (int i = 0; i < assesments_count; i++) {
                    scanf("%d", assesments + i);
                }
                printf("\n");
                addStudent(students, &count, name, surname, class, assesments, assesments_count);
                break;
            case PRINT_ALL_STUDENTS:
                printStudent(students, count);
                break;
            case FIND_TOP_STUDENT:
                int indexOfTopStudent = findTopStudent(students, count);
                struct Student topStudent = {0};
                topStudent = students[indexOfTopStudent];
                printf("The best student with average score: %s %s, %d class\nAverage score - %.2f\n\n", topStudent.name, topStudent.surname, topStudent.class, topStudent.average_score);
                break;
            case EXIT:
                exit = 0;
                break;
            default:
                break;
        }
    }
}

void addStudent(struct Student *st, int* count, char* name, char* family, int class, int* assesments, int assesments_count) {
    strcpy(st[*count].name, name);
    strcpy(st[*count].surname, family);
    st[*count].class = class;
    memcpy(st[*count].assesments, assesments, assesments_count * sizeof(int));
    st[*count].assesments_count = assesments_count;
    st[*count].average_score = calculateAverage(st, *count);
    (*count)++;
}
void printStudent(struct Student *st, int count) {
    for (int i = 0; i < count; i++) {
        printf("Name - %s\nSurname - %s\nClass - %d\nAverage score - %.2f\n", st[i].name, st[i].surname, st[i].class, st[i].average_score);
        
        printf("Assesments\n");
        for (int j = 0; j < st[i].assesments_count; j++) {
            printf("%d ", st[i].assesments[j]);
        }
        printf("\n\n");       
    }
}

float calculateAverage(struct Student *st, int count) {
    int result = 0;                                         // Чтобы не было мусорного значения
    for (int i = 0; i < st[count].assesments_count; i++) {
        result += st[count].assesments[i];
    }
    return result / (float)st[count].assesments_count;
}

int findTopStudent(struct Student *st, int count) {
    float max = st[0].average_score;
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (st[i].average_score > max) {
            max = st[i].average_score;
            index = i;
        }
    }
    return index;
}
