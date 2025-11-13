#include <stdio.h>
#include <string.h>

enum {name_length = 15, family_length = 20, students_length = 5, assesments_length = 30};

struct Student {
    char name[name_length];
    char family[family_length];
    int class;
    int assesments[assesments_length];
    float average_score;
    int assesments_count;
};

void addStudent(struct Student *st, int* count, char* name, char* family, int class, int* assesments, int assesments_count);
void printStudent(struct Student *st, int count);
float calculateAverage(struct Student *st, int count);
int findTopStudent(struct Student *st, int count);


int main() {
    struct Student students[students_length];
    int count = 0;
    addStudent(students, &count, "Jake", "White", 11, (int[]){3, 2, 4, 4, 5, 3}, 6);
    printStudent(students, count);
    addStudent(students, &count, "Walter", "Black", 10, (int[]){5, 3, 2, 5, 4, 2}, 6);
    printStudent(students, count);
    addStudent(students, &count, "Saul", "Goodman", 12, (int[]){5, 5, 3, 5, 4, 5, 4}, 7);
    printStudent(students, count);
    addStudent(students, &count, "Mike", "Wazowsky", 9, (int[]){3, 2, 3, 4, 5, 3, 2, 4}, 8);
    printStudent(students, count);

    int indexOfTopStudent = findTopStudent(students, count);
    struct Student topStudent = {0};
    topStudent = students[indexOfTopStudent];

    printf("The best student with average score: %s %s, %d class\nAverage score - %.2f\n", topStudent.name, topStudent.family, topStudent.class, topStudent.average_score);
}

void addStudent(struct Student *st, int* count, char* name, char* family, int class, int* assesments, int assesments_count) {
    (*count)++;
    strcpy(st[*count].name, name);
    strcpy(st[*count].family, family);
    st[*count].class = class;
    memcpy(st[*count].assesments, assesments, assesments_count * sizeof(int));
    st[*count].assesments_count = assesments_count;
    st[*count].average_score = calculateAverage(st, *count);

}
void printStudent(struct Student *st, int count) {
    printf("Name - %s\nFamily - %s\nClass - %d\nAverage score - %.2f\n", st[count].name, st[count].family, st[count].class, st[count].average_score);
    
    printf("Assesments\n");
    for (int i = 0; i < st[count].assesments_count; i++) {
        printf("%d ", st[count].assesments[i]);
    }
    printf("\n\n");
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
