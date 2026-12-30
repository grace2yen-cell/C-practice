// student.c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "student.h"

// 잘못된 파일을 덮어써서 데이터가 사라지지 않도록, 읽기를 멈추고 종료하는 함수
static void stop_Reading(FILE* file, Student* students, int lineNumber) {
    printf("students.txt %d번째 줄의 형식이 올바르지 않습니다. 파일을 고친 뒤 다시 실행하세요.\n", lineNumber);
    free(students);
    fclose(file);
    exit(EXIT_FAILURE);
}

void read_Students(Student** students, int* numStudents) {
    FILE* file;
    errno_t err;

    err = fopen_s(&file, "students.txt", "r");
    if (err != 0) {
        printf("students.txt 파일이 존재하지 않습니다. 파일을 생성합니다.\n");

        err = fopen_s(&file, "students.txt", "w");
        if (err != 0) {
            perror("새 파일 생성 실패");
            exit(EXIT_FAILURE);
        }

        *numStudents = 0;
        *students = NULL;
        fclose(file);
        return;
    }

    *numStudents = 0;
    *students = NULL;

    // 첫 줄은 학생 수 (실제 학생 수는 아래에서 읽은 줄 수로 계산)
    char line[256];
    int count;
    if (fgets(line, sizeof(line), file) == NULL) {
        printf("파일이 비어 있습니다.\n");
        fclose(file);
        return;
    }
    if (sscanf_s(line, "%d", &count) != 1) {
        stop_Reading(file, *students, 1);
    }

    int capacity = 0;
    for (int lineNumber = 2; fgets(line, sizeof(line), file) != NULL; ++lineNumber) {
        // 빈 줄은 무시
        if (line[strspn(line, " \t\r\n")] == '\0') {
            continue;
        }

        Student student = { 0 };
        char extra;
        if (sscanf_s(line, "%8s %20s %13s %8s %c %d %30s %c",
            student.id, (unsigned int)sizeof(student.id),
            student.name, (unsigned int)sizeof(student.name),
            student.tel, (unsigned int)sizeof(student.tel),
            student.birth, (unsigned int)sizeof(student.birth),
            &student.gender, (unsigned int)sizeof(student.gender),
            &student.height,
            student.email, (unsigned int)sizeof(student.email),
            &extra, (unsigned int)sizeof(extra)) != 7) {
            stop_Reading(file, *students, lineNumber);
        }

        if (*numStudents == capacity) {
            capacity += REALLOC_INCREMENT;
            Student* resized = (Student*)realloc(*students, capacity * sizeof(Student));
            if (resized == NULL) {
                perror("메모리 할당 오류");
                exit(EXIT_FAILURE);
            }
            *students = resized;
        }
        (*students)[(*numStudents)++] = student;
    }

    printf("기존 students.txt 파일에서 학생 정보를 읽었습니다.\n");
    fclose(file);
}

void show_Students(const Student* students, int numStudents) {
    printf("  학번\t\t 이름\t    전화\t생년월일\t성\t키\t    이메일\n");
    for (int i = 0; i < numStudents; ++i) {
        printf("%s\t%s\t%s\t%s\t%c\t%d\t%s\n",
            students[i].id, students[i].name, students[i].tel,
            students[i].birth, students[i].gender, students[i].height, students[i].email);
    }
}

void add_Student(Student** students, int* numStudents, const char* id, const char* name,
    const char* tel, const char* birth, char gender, int height, const char* email) {
    *students = (Student*)realloc(*students, (*numStudents + 1) * sizeof(Student));
    if (*students == NULL) {
        perror("메모리 재할당 오류");
        exit(EXIT_FAILURE);
    }

    Student* newStudent = &((*students)[*numStudents]);
    strncpy_s(newStudent->id, sizeof(newStudent->id), id, _TRUNCATE);
    strncpy_s(newStudent->name, sizeof(newStudent->name), name, _TRUNCATE);
    strncpy_s(newStudent->tel, sizeof(newStudent->tel), tel, _TRUNCATE);
    strncpy_s(newStudent->birth, sizeof(newStudent->birth), birth, _TRUNCATE);
    newStudent->gender = gender;
    newStudent->height = height;
    strncpy_s(newStudent->email, sizeof(newStudent->email), email, _TRUNCATE);

    printf("\n%s의 정보가 추가되었습니다.\n", newStudent->name);
    (*numStudents)++;
}

void delete_Student(Student** students, int* numStudents, const char* id) {
    int index = find_Id(*students, *numStudents, id);
    if (index != -1) {
        printf("%s 학생의 정보가 삭제되었습니다.\n", (*students)[index].name);
        (*numStudents)--;

        // 해당 인덱스에 더 이상 유효한 데이터가 없다면 출력하지 않음
        if (index < *numStudents) {
            // 학생 정보를 삭제
            for (int i = index; i < *numStudents; ++i) {
                (*students)[i] = (*students)[i + 1];
            }
        }

    }
    else {
        printf("%s 학번의 학생이 없습니다.\n", id);
    }
}

int find_Id(const Student* students, int numStudents, const char* id) {
    for (int i = 0; i < numStudents; ++i) {
        if (strcmp(students[i].id, id) == 0) {
            return i; // 학생을 찾은 경우 인덱스 반환
        }
    }
    return -1; // 학생을 찾지 못한 경우 -1 반환
}

// 원본 순서는 그대로 두고, 복사본을 키 순으로 정렬해 출력하는 함수
void show_Sorted_By_Height(const Student* students, int numStudents) {
    if (numStudents == 0) {
        show_Students(students, numStudents);
        return;
    }

    Student* sorted = (Student*)malloc(numStudents * sizeof(Student));
    if (sorted == NULL) {
        perror("메모리 할당 오류");
        return;
    }

    memcpy(sorted, students, numStudents * sizeof(Student));
    qsort(sorted, numStudents, sizeof(Student), compare_Height);
    show_Students(sorted, numStudents);
    free(sorted);
}

// compare_Height 함수의 정의
int compare_Height(const void* a, const void* b) {
    const Student* studentA = (const Student*)a;
    const Student* studentB = (const Student*)b;

    // 키를 비교
    if (studentA->height > studentB->height) {
        return -1;
    }
    else if (studentA->height < studentB->height) {
        return 1;
    }
    else {
        return 0;
    }
}

void save(const Student* students, int numStudents) {
    FILE* file;
    errno_t err = fopen_s(&file, "students.txt", "w");
    if (err != 0) {
        perror("파일 열기 실패");
        exit(EXIT_FAILURE);
    }

    printf("students.txt 파일로 정보를 저장하였습니다.\n");
    fprintf(file, "%d\n", numStudents);
    for (int i = 0; i < numStudents; ++i) {
        fprintf(file, "%s\t%s\t%s\t%s\t%c\t%d\t%s\n",
            students[i].id, students[i].name, students[i].tel,
            students[i].birth, students[i].gender, students[i].height, students[i].email);
    }

    fclose(file);
}
