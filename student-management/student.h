// student.h
#pragma once

#ifndef STUDENT_H
#define STUDENT_H

#define ID_LENGTH 8
#define BIRTH_LENGTH 8
#define NAME_LENGTH 20
#define TEL_LENGTH 13
#define EMAIL_LENGTH 30
#define REALLOC_INCREMENT 10

typedef struct {
    char id[ID_LENGTH + 1];
    char name[NAME_LENGTH + 1];
    char tel[TEL_LENGTH + 1];
    char birth[BIRTH_LENGTH + 1];
    char gender;
    int height;
    char email[EMAIL_LENGTH + 1];
} Student;

void read_Students(Student** students, int* numStudents);
void show_Students(const Student* students, int numStudents);
void add_Student(Student** students, int* numStudents, const char* id, const char* name, const char* tel, const char* birth, char gender, int height, const char* email);
void delete_Student(Student** students, int* numStudents, const char* id);
void show_Sorted_By_Height(const Student* students, int numStudents);
void save(const Student* students, int numStudents);
int compare_Height(const void* a, const void* b);
int find_Id(const Student students[], int numStudents, const char* id); //주어진 학번에 해당하는 학생의 인덱스를 찾는 함수

#endif
