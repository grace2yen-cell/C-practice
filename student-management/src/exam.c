//exam.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "exam.h"

// 중간/기말 평균 계산 함수 정의
float avg(int midterm, int final) {
    return (midterm + final) / 2.0f;
}

// 평균에 따른 학점 계산 함수 정의
const char* grade(float average) {
    if (average >= 95) {
        return "A+";
    }
    else if (average >= 90) {
        return "A";
    }
    else if (average >= 85) {
        return "B+";
    }
    else if (average >= 80) {
        return "B";
    }
    else if (average >= 75) {
        return "C+";
    }
    else if (average >= 70) {
        return "C";
    }
    else if (average >= 65) {
        return "D+";
    }
    else if (average >= 60) {
        return "D";
    }
    else {
        return "F";
    }
}


// exam 파일에서 시험 결과를 읽어오는 함수
void read_Exams(Exam exams[], int* numExams) {
    FILE* file;
    errno_t err;

    setlocale(LC_ALL, "ko-KR");

    // 파일 열기 (읽기 모드, ANSI)
    err = fopen_s(&file, "exam.txt", "rt");
    if (err != 0) {
        perror("exam.txt 파일이 없습니다.");
        exit(EXIT_FAILURE);
    }

    printf("exam.txt 파일에서 정보를 읽었습니다.\n");

    *numExams = 0;

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        Exam exam = { 0 };  // 시험 성적이 공란이면 0으로 처리

        // 학생 정보가 없는 경우 무시
        if (sscanf_s(line, "%8s %20s %d %d", exam.id, (unsigned int)sizeof(exam.id),
            exam.name, (unsigned int)sizeof(exam.name),
            &exam.midterm, &exam.final) < 2) {
            continue;
        }

        if (*numExams >= MAX_EXAMS) {
            fprintf(stderr, "시험 정보는 %d개까지만 읽습니다.\n", MAX_EXAMS);
            break;
        }

        // 시험 성적이 음수인 경우 0으로 처리
        if (exam.midterm < 0 || exam.final < 0) {
            exam.midterm = 0;
            exam.final = 0;
        }

        exams[(*numExams)++] = exam;
    }

    fclose(file);
}

// exam 결과 출력 함수
void show_Exams(const Exam exams[], int numExams) {
    printf("  학번\t\t이름\t중간\t기말\t평균\t학점\n");
    for (int i = 0; i < numExams; i++) {
        printf("%8s\t%s\t%d\t%d\t%.1f\t%s\n", exams[i].id, exams[i].name,
            exams[i].midterm, exams[i].final,
            avg(exams[i].midterm, exams[i].final),
            grade(avg(exams[i].midterm, exams[i].final)));
    }
}
