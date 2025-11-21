#include <stdio.h>
#include <string.h>

typedef struct {
    int roll;
    char name[50];
    float marks;
} Student;

int linearSearch(Student s[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (s[i].roll == key) return i;
    }
    return -1;
}

int binarySearch(Student s[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (s[mid].roll == key) return mid;
        else if (key < s[mid].roll) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

void merge(Student s[], int l, int mid, int r) {
    Student temp[1000];
    int i = l, j = mid + 1, k = 0;

    while (i <= mid && j <= r) {
        if (s[i].roll <= s[j].roll) temp[k++] = s[i++];
        else temp[k++] = s[j++];
    }
    while (i <= mid) temp[k++] = s[i++];
    while (j <= r) temp[k++] = s[j++];

    for (int x = l; x <= r; x++) s[x] = temp[x - l];
}

void mergeSort(Student s[], int l, int r) {
    if (l < r) {
        int mid = (l + r) / 2;
        mergeSort(s, l, mid);
        mergeSort(s, mid + 1, r);
        merge(s, l, mid, r);
    }
}

int partitionQS(Student s[], int low, int high) {
    int pivot = s[high].roll;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (s[j].roll < pivot) {
            i++;
            Student temp = s[i];
            s[i] = s[j];
            s[j] = temp;
        }
    }
    Student temp = s[i + 1];
    s[i + 1] = s[high];
    s[high] = temp;
    return i + 1;
}

void quickSort(Student s[], int low, int high) {
    if (low < high) {
        int pi = partitionQS(s, low, high);
        quickSort(s, low, pi - 1);
        quickSort(s, pi + 1, high);
    }
}

void display(Student s[], int n) {
    printf("\n---- Student Records ----\n");
    printf("Roll\tName\tMarks\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%s\t%.2f\n", s[i].roll, s[i].name, s[i].marks);
    }
}

int main() {
    Student students[100];
    int count = 0, choice;

    while (1) {
        printf("\n===== Student Record Management System =====");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Linear Search");
        printf("\n4. Binary Search (sort first)");
        printf("\n5. Sort using Merge Sort");
        printf("\n6. Sort using Quick Sort");
        printf("\n7. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter Roll: ");
            scanf("%d", &students[count].roll);
            printf("Enter Name: ");
            scanf("%s", students[count].name);
            printf("Enter Marks: ");
            scanf("%f", &students[count].marks);
            count++;
        }

        else if (choice == 2) {
            display(students, count);
        }

        else if (choice == 3) {
            int key;
            printf("Enter Roll to search: ");
            scanf("%d", &key);
            int index = linearSearch(students, count, key);
            if (index != -1)
                printf("Student Found: %s\n", students[index].name);
            else
                printf("Not Found\n");
        }

        else if (choice == 4) {
            for (int i = 0; i < count - 1; i++) {
                for (int j = i + 1; j < count; j++) {
                    if (students[i].roll > students[j].roll) {
                        Student t = students[i];
                        students[i] = students[j];
                        students[j] = t;
                    }
                }
            }
            int key;
            printf("Enter Roll to search: ");
            scanf("%d", &key);
            int index = binarySearch(students, count, key);
            if (index != -1)
                printf("Student Found: %s\n", students[index].name);
            else
                printf("Not Found\n");
        }

        else if (choice == 5) {
            mergeSort(students, 0, count - 1);
            printf("Sorted using Merge Sort.\n");
        }

        else if (choice == 6) {
            quickSort(students, 0, count - 1);
            printf("Sorted using Quick Sort.\n");
        }

        else if (choice == 7) {
            printf("Exiting...\n");
            break;
        }

        else {
            printf("Invalid Choice!\n");
        }
    }
    return 0;
}