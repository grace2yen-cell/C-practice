//exam.h
#pragma once

#ifndef EXAM_H
#define EXAM_H

#define MAX_EXAMS 20
#define EXAM_NAME_LENGTH 20

typedef struct {
    char id[9];
    char name[EXAM_NAME_LENGTH + 1];
    int midterm; //중간고사
    int final; // 기말고사
} Exam;

float avg(int midterm, int final);
const char* grade(float average);
void read_Exams(Exam exams[], int* numExams);
void show_Exams(const Exam exams[], int numExams);

#endif
