// class.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "student.h"
#include "exam.h"

#define LINE_LENGTH 256

// 한 줄을 입력받아 앞뒤 공백을 제거하는 함수 (입력이 끝나면 false 반환)
static bool read_Line(char* line, int size) {
    if (fgets(line, size, stdin) == NULL) {
        return false;
    }

    // 버퍼보다 긴 입력은 나머지를 버림
    if (strchr(line, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    size_t start = strspn(line, " \t\r\n");
    memmove(line, line + start, strlen(line + start) + 1);

    size_t length = strlen(line);
    while (length > 0 && strchr(" \t\r\n", line[length - 1]) != NULL) {
        line[--length] = '\0';
    }
    return true;
}

// 올바른 값이 들어올 때까지 문자열을 입력받는 함수
static bool read_Text(const char* prompt, char* value, size_t size) {
    char line[LINE_LENGTH];

    while (1) {
        printf("%s", prompt);
        if (!read_Line(line, sizeof(line))) {
            return false;
        }

        // 파일에서 공백으로 항목을 구분하므로 값 안에는 공백을 허용하지 않음
        if (line[0] == '\0' || strpbrk(line, " \t") != NULL) {
            printf("공백 없이 값을 입력하세요.\n");
        }
        else if (strlen(line) >= size) {
            printf("너무 깁니다. (영문 %d자, 한글 %d자 이내)\n", (int)(size - 1), (int)((size - 1) / 2));
        }
        else {
            strcpy_s(value, size, line);
            return true;
        }
    }
}

// 성별(m/f)을 입력받는 함수
static bool read_Gender(char* gender) {
    char line[LINE_LENGTH];

    printf("성 (m/f): ");
    while (read_Line(line, sizeof(line))) {
        if (strcmp(line, "m") == 0 || strcmp(line, "f") == 0) {
            *gender = line[0];
            return true;
        }
        printf("올바른 성별 값을 입력하세요. (m/f): "); //실행 도중 많이 틀려서 추가
    }
    return false;
}

// 키를 입력받는 함수
static bool read_Height(int* height) {
    char line[LINE_LENGTH];

    printf("키: ");
    while (read_Line(line, sizeof(line))) {
        char* end;
        long value = strtol(line, &end, 10);
        if (end != line && *end == '\0' && value > 0 && value <= 300) {
            *height = (int)value;
            return true;
        }
        printf("키는 1~300 사이의 정수로 입력하세요: ");
    }
    return false;
}

int main() {
    Student* students = NULL;
    int numStudents = 0;

    Exam exams[MAX_EXAMS];
    int numExams = 0;

    // 시험 결과 파일을 읽어옴
    read_Exams(exams, &numExams);

    //학생 정보 파일을 읽어옴
    read_Students(&students, &numStudents);

    char command[LINE_LENGTH];

    while (1) {
        printf("\n");
        printf(">>> ");
        if (!read_Line(command, sizeof(command))) {
            break;  // 입력이 끝나면 저장하지 않고 종료
        }

        if (strcmp(command, "show") == 0) {
            show_Students(students, numStudents);
        }
        else if (strcmp(command, "add") == 0) {
            char id[ID_LENGTH + 1];
            char name[NAME_LENGTH + 1];
            char tel[TEL_LENGTH + 1];
            char birth[BIRTH_LENGTH + 1];
            char gender;
            int height;
            char email[EMAIL_LENGTH + 1];

            if (!read_Text("학번: ", id, sizeof(id))) {
                break;
            }
            if (find_Id(students, numStudents, id) != -1) {
                printf("이미 등록된 학번입니다.\n");
                continue;
            }

            if (!read_Text("이름: ", name, sizeof(name))
                || !read_Text("전화: ", tel, sizeof(tel))
                || !read_Text("생년월일: ", birth, sizeof(birth))
                || !read_Gender(&gender)
                || !read_Height(&height)
                || !read_Text("이메일: ", email, sizeof(email))) {
                break;
            }

            add_Student(&students, &numStudents, id, name, tel, birth, gender, height, email);
        }
        else if (strcmp(command, "del") == 0) {
            char id[ID_LENGTH + 1];
            if (!read_Text("삭제할 학생의 학번을 입력하세요: ", id, sizeof(id))) {
                break;
            }

            delete_Student(&students, &numStudents, id);
        }
        else if (strcmp(command, "sort") == 0) {
            show_Sorted_By_Height(students, numStudents);
        }
        else if (strcmp(command, "exam") == 0) {
            show_Exams(exams, numExams);
        }
        else if (strcmp(command, "quit") == 0) {
            save(students, numStudents);
            printf("종료합니다.\n");
            break;
        }
        else {
            printf("잘못된 명령어입니다.\n");
        }
    }

    // 동적 할당 해제
    free(students);

    return 0;
}
