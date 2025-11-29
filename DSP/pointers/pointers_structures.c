#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    // Stack allocation
    Student s1;
    Student *ptr1 = &s1;
    
    // Access using dot operator
    s1.age = 20;
    
    // Access using arrow operator
    ptr1->age = 21;
    strcpy(ptr1->name, "Alice");
    ptr1->gpa = 3.8;
    
    printf("Student: %s, Age: %d, GPA: %.2f\n",
           ptr1->name, ptr1->age, ptr1->gpa);
    
    // Heap allocation
    Student *ptr2 = (Student*)malloc(sizeof(Student));
    if (ptr2 != NULL) {
        strcpy(ptr2->name, "Bob");
        ptr2->age = 22;
        ptr2->gpa = 3.5;
        
        printf("Student: %s, Age: %d, GPA: %.2f\n",
               ptr2->name, ptr2->age, ptr2->gpa);
        
        free(ptr2);
    }
    
    return 0;
}