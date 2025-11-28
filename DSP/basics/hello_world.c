#include<stdio.h>

int main() {
    printf("Hello, World!");
    int marks[] = {85, 90, 78, 92, 88};
    int students[][5] = {
        {85, 90, 78, 92, 88},
        {80, 85, 88, 90, 86},
        {78, 82, 84, 88, 80}
    };

    for(int i=0; i<5; i++) {
        printf("\nMark %d: %d", i+1, marks[i]);
    }

    for(int i=0; i<3; i++) {
        printf("\nStudent %d marks: ", i+1);
        for(int j=0; j<5; j++) {
            printf("%d ", students[i][j]);
        }
    }
    
    return 0;
}