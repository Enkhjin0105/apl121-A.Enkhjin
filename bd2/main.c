#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 64
#define DATA_FILE "bd2/data/students.txt"

typedef struct {
    int id;
    char name[NAME_LEN];
    int credits;
    double gpa;
} Student;

void clear_input_buffer(void);
void trim_newline(char *s);
void load_students(Student arr[], int *count, const char *filename);
void save_students(const Student arr[], int count, const char *filename);
void add_student(Student arr[], int *count);
void print_students(const Student arr[], int count);
int find_student_by_id(const Student arr[], int count, int id);
void sort_by_gpa(Student arr[], int count);
int sum_credits_recursive(const Student arr[], int count, int idx);

int main(void) {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice = 0;

    load_students(students, &count, DATA_FILE);

    do {
        printf("\n=== ОЮУТНЫ ДҮНГИЙН СИСТЕМ ===\n");
        printf("1. Оюутан бүртгэх\n");
        printf("2. Жагсаалт харах\n");
        printf("3. ID-аар хайх\n");
        printf("4. Голч дүнгээр эрэмбэлэх\n");
        printf("5. Нийт кредит (рекурс) ба хадгалаад гарах\n");
        printf("Сонголт: ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Буруу оролт! Бүхэл тоо оруулна уу.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: add_student(students, &count); break;
            case 2: print_students(students, count); break;
            case 3: {
                int id;
                printf("Хайх ID: ");
                if (scanf("%d", &id) == 1) {
                    clear_input_buffer();
                    int idx = find_student_by_id(students, count, id);
                    if (idx >= 0) {
                        printf("Олдлоо: %d | %s | Кредит: %d | GPA: %.2f\n",
                               students[idx].id, students[idx].name,
                               students[idx].credits, students[idx].gpa);
                    } else {
                        printf("Оюутан олдсонгүй.\n");
                    }
                } else {
                    clear_input_buffer();
                    printf("Буруу ID!\n");
                }
                break;
            }
            case 4: sort_by_gpa(students, count); break;
            case 5:
                printf("Нийт кредит: %d\n", sum_credits_recursive(students, count, 0));
                save_students(students, count, DATA_FILE);
                printf("Хадгаллаа. Гарах...\n");
                break;
            default: printf("1-5 хооронд тоо оруулна уу.\n");
        }
    } while (choice != 5);

    return 0;
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

void load_students(Student arr[], int *count, const char *filename) {
    FILE *fp = fopen(filename, "r");
    *count = 0;
    if (fp == NULL) {
        return;
    }

    while (*count < MAX_STUDENTS) {
        Student s;
        if (fscanf(fp, "%d|%63[^|]|%d|%lf\n", &s.id, s.name, &s.credits, &s.gpa) == 4) {
            arr[*count] = s;
            (*count)++;
        } else {
            break;
        }
    }
    fclose(fp);
}

void save_students(const Student arr[], int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Файл хадгалж чадсангүй: %s\n", filename);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%d|%.2f\n", arr[i].id, arr[i].name, arr[i].credits, arr[i].gpa);
    }
    fclose(fp);
}

void add_student(Student arr[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Хадгалах дээд хязгаар (%d) дүүрсэн байна.\n", MAX_STUDENTS);
        return;
    }

    Student s;
    printf("ID дугаар: ");
    if (scanf("%d", &s.id) != 1) {
        clear_input_buffer();
        printf("Буруу ID!\n");
        return;
    }
    clear_input_buffer();

    if (find_student_by_id(arr, *count, s.id) >= 0) {
        printf("Энэ ID аль хэдийн бүртгэгдсэн байна.\n");
        return;
    }

    printf("Нэр: ");
    if (fgets(s.name, NAME_LEN, stdin) == NULL) {
        printf("Нэр уншихад алдаа гарлаа.\n");
        return;
    }
    trim_newline(s.name);
    if (strlen(s.name) == 0) {
        strcpy(s.name, "Unknown");
    }

    printf("Кредит: ");
    if (scanf("%d", &s.credits) != 1 || s.credits < 0) {
        clear_input_buffer();
        printf("Буруу кредит!\n");
        return;
    }
    clear_input_buffer();

    printf("Голч дүн (0.0 - 4.0): ");
    if (scanf("%lf", &s.gpa) != 1 || s.gpa < 0.0 || s.gpa > 4.0) {
        clear_input_buffer();
        printf("Буруу голч дүн!\n");
        return;
    }
    clear_input_buffer();

    arr[*count] = s;
    (*count)++;
    printf("Оюутан амжилттай бүртгэгдлээ.\n");
}

void print_students(const Student arr[], int count) {
    if (count == 0) {
        printf("Бүртгэлтэй оюутан алга.\n");
        return;
    }

    printf("\n%-8s %-25s %-10s %-6s\n", "ID", "Нэр", "Кредит", "GPA");
    printf("-------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-8d %-25s %-10d %-6.2f\n", arr[i].id, arr[i].name, arr[i].credits, arr[i].gpa);
    }
}

int find_student_by_id(const Student arr[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (arr[i].id == id) {
            return i;
        }
    }
    return -1;
}

void sort_by_gpa(Student arr[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (arr[j].gpa < arr[j + 1].gpa) {
                Student tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
    printf("Голч дүнгээр (ихээс бага руу) эрэмбэллээ.\n");
}

int sum_credits_recursive(const Student arr[], int count, int idx) {
    if (idx >= count) {
        return 0;
    }
    return arr[idx].credits + sum_credits_recursive(arr, count, idx + 1);
}
