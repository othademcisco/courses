# Structures in C - Building Complex Data Types

## 📚 Table of Contents

1. [Introduction](#introduction)
2. [Basic Structure](#basic-structure)
3. [Structures with Pointers](#structures-with-pointers)
4. [Array of Structures](#array-of-structures)
5. [Nested Structures](#nested-structures)
6. [Practical Examples](#practical-examples)

---

## Introduction

A **structure** is a user-defined data type that groups related variables of different types under a single name.

---

## Basic Structure

```c
#include <stdio.h>
#include <string.h>

// Define structure
typedef struct {
    char name[50];
    int roll_number;
    float gpa;
} Student;

int main() {
    // Declare and initialize
    Student s1;
    strcpy(s1.name, "Alice");
    s1.roll_number = 101;
    s1.gpa = 3.8;
    
    printf("Student: %s\n", s1.name);
    printf("Roll: %d\n", s1.roll_number);
    printf("GPA: %.2f\n", s1.gpa);
    
    // Initialize at declaration
    Student s2 = {"Bob", 102, 3.5};
    
    return 0;
}
```

---

## Structures with Pointers

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char title[100];
    char author[50];
    int year;
} Book;

int main() {
    // Dynamic allocation
    Book *book = (Book*)malloc(sizeof(Book));
    
    if (book != NULL) {
        strcpy(book->title, "C Programming");
        strcpy(book->author, "K&R");
        book->year = 1978;
        
        printf("Book: %s by %s (%d)\n",
               book->title, book->author, book->year);
        
        free(book);
    }
    
    return 0;
}
```

---

## Array of Structures

```c
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float salary;
} Employee;

int main() {
    Employee employees[3];
    
    // Input data
    for (int i = 0; i < 3; i++) {
        employees[i].id = i + 1;
        sprintf(employees[i].name, "Employee%d", i + 1);
        employees[i].salary = 50000.0 + i * 5000;
    }
    
    // Display data
    printf("Employee Database:\n");
    for (int i = 0; i < 3; i++) {
        printf("ID: %d, Name: %s, Salary: $%.2f\n",
               employees[i].id,
               employees[i].name,
               employees[i].salary);
    }
    
    return 0;
}
```

---

## Nested Structures

```c
#include <stdio.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char name[50];
    Date birth_date;
    Date join_date;
} Person;

int main() {
    Person p;
    
    strcpy(p.name, "John Doe");
    p.birth_date.day = 15;
    p.birth_date.month = 8;
    p.birth_date.year = 1990;
    
    p.join_date.day = 1;
    p.join_date.month = 6;
    p.join_date.year = 2020;
    
    printf("Name: %s\n", p.name);
    printf("Birth: %d/%d/%d\n",
           p.birth_date.day,
           p.birth_date.month,
           p.birth_date.year);
    printf("Joined: %d/%d/%d\n",
           p.join_date.day,
           p.join_date.month,
           p.join_date.year);
    
    return 0;
}
```

---

## Practical Examples

### Student Management System

```c
#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[50];
    int age;
    float marks[5];  // 5 subjects
    float average;
} Student;

float calculateAverage(float marks[], int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) {
        sum += marks[i];
    }
    return sum / n;
}

void displayStudent(Student s) {
    printf("\nID: %d\n", s.id);
    printf("Name: %s\n", s.name);
    printf("Age: %d\n", s.age);
    printf("Marks: ");
    for (int i = 0; i < 5; i++) {
        printf("%.2f ", s.marks[i]);
    }
    printf("\nAverage: %.2f\n", s.average);
}

int main() {
    Student students[MAX_STUDENTS];
    int count = 0;
    
    // Add sample students
    students[count].id = 1;
    strcpy(students[count].name, "Alice");
    students[count].age = 20;
    float marks1[] = {85, 90, 88, 92, 87};
    memcpy(students[count].marks, marks1, sizeof(marks1));
    students[count].average = calculateAverage(marks1, 5);
    count++;
    
    students[count].id = 2;
    strcpy(students[count].name, "Bob");
    students[count].age = 21;
    float marks2[] = {78, 82, 85, 80, 83};
    memcpy(students[count].marks, marks2, sizeof(marks2));
    students[count].average = calculateAverage(marks2, 5);
    count++;
    
    // Display all students
    printf("=== Student Records ===\n");
    for (int i = 0; i < count; i++) {
        displayStudent(students[i]);
    }
    
    return 0;
}
```

---

**Previous**: [← Pointers](05_Pointers.md) | **Next**: [Trees →](07_Trees.md)

*📌 Structures are the building blocks for complex data types in C!*
