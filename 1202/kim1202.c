#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STUDENTS 50000
#define MAX_LINE 256
#define MAX_K 2000
#define CSV_FILE "students.csv"

typedef struct {
    char id[32];
    char name[64];
    char gender[16];
    int kor;
    int eng;
    int math;
    int total;
} Student;

long long comp_count = 0;

int compare_names(const char* a, const char* b) {
    comp_count++;
    return strcmp(a, b);
}

int load_csv(const char* filename, Student arr[]) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        return -1;
    }

    char line[MAX_LINE];
    int count = 0;

    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) && count < MAX_STUDENTS) {
        line[strcspn(line, "\r\n")] = 0;
        if (strlen(line) == 0) continue;

        char* token = strtok(line, ",");
        if (!token) continue;
        strncpy(arr[count].id, token, sizeof(arr[count].id) - 1);
        arr[count].id[sizeof(arr[count].id) - 1] = '\0';

        token = strtok(NULL, ",");
        if (!token) continue;
        strncpy(arr[count].name, token, sizeof(arr[count].name) - 1);
        arr[count].name[sizeof(arr[count].name) - 1] = '\0';

        token = strtok(NULL, ",");
        if (!token) continue;
        strncpy(arr[count].gender, token, sizeof(arr[count].gender) - 1);
        arr[count].gender[sizeof(arr[count].gender) - 1] = '\0';

        token = strtok(NULL, ",");
        arr[count].kor = token ? atoi(token) : 0;

        token = strtok(NULL, ",");
        arr[count].eng = token ? atoi(token) : 0;

        token = strtok(NULL, ",");
        arr[count].math = token ? atoi(token) : 0;

        arr[count].total = arr[count].kor + arr[count].eng + arr[count].math;
        count++;
    }

    fclose(fp);
    return count;
}

void swap(Student* a, Student* b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Student arr[], int low, int high) {
    int mid = low + (high - low) / 2;
    swap(&arr[mid], &arr[high]);
    char pivot[64];
    strcpy(pivot, arr[high].name);

    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (compare_names(arr[j].name, pivot) <= 0) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quick_sort(Student arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int sequential_search(Student arr[], int n, const char* target, int print_flag) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (compare_names(arr[i].name, target) == 0) {
            found++;
            if (print_flag) {
                printf("Search Result\n");
                printf("ID      : %s\n", arr[i].id);
                printf("Name    : %s\n", arr[i].name);
                printf("Korean  : %d\n", arr[i].kor);
                printf("English : %d\n", arr[i].eng);
                printf("Math    : %d\n", arr[i].math);
                printf("Total   : %d\n\n", arr[i].total);
            }
        }
    }
    return found;
}

int binary_search(Student arr[], int n, const char* target, int print_flag) {
    int low = 0, high = n - 1;
    int found_idx = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = compare_names(arr[mid].name, target);
        if (cmp == 0) {
            found_idx = mid;
            break;
        }
        else if (cmp < 0) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    if (found_idx == -1) return 0;

    int left = found_idx;
    while (left - 1 >= 0 && compare_names(arr[left - 1].name, target) == 0) {
        left--;
    }

    int right = found_idx;
    while (right + 1 < n && compare_names(arr[right + 1].name, target) == 0) {
        right++;
    }

    int found = right - left + 1;
    if (print_flag) {
        for (int i = left; i <= right; i++) {
            printf("Search Result\n");
            printf("ID      : %s\n", arr[i].id);
            printf("Name    : %s\n", arr[i].name);
            printf("Korean  : %d\n", arr[i].kor);
            printf("English : %d\n", arr[i].eng);
            printf("Math    : %d\n", arr[i].math);
            printf("Total   : %d\n\n", arr[i].total);
        }
    }
    return found;
}

int main() {
    Student* orig_arr = (Student*)malloc(sizeof(Student) * MAX_STUDENTS);
    Student* sorted_arr = (Student*)malloc(sizeof(Student) * MAX_STUDENTS);

    if (!orig_arr || !sorted_arr) {
        return 1;
    }

    int n = load_csv(CSV_FILE, orig_arr);
    if (n <= 0) {
        printf("Failed to load CSV file: %s\n", CSV_FILE);
        free(orig_arr);
        free(sorted_arr);
        return 1;
    }

    memcpy(sorted_arr, orig_arr, sizeof(Student) * n);

    comp_count = 0;
    quick_sort(sorted_arr, 0, n - 1);
    long long sort_comparisons = comp_count;

    char input_name[64];
    printf("Enter student name to search: ");
    if (scanf("%63s", input_name) == 1) {
        comp_count = 0;
        int found = sequential_search(orig_arr, n, input_name, 1);
        if (!found) {
            printf("Search Result\nName    : %s (Not Found)\n\n", input_name);
        }
    }

    char queries[MAX_K][64];
    srand((unsigned int)time(NULL));
    for (int i = 0; i < MAX_K; i++) {
        if (i % 5 == 0) {
            strcpy(queries[i], "NON_EXISTENT_STUDENT_999");
        }
        else {
            int rand_idx = rand() % n;
            strcpy(queries[i], orig_arr[rand_idx].name);
        }
    }

    int k_steps[] = { 10, 50, 100, 200, 500, 1000, 1500, 2000 };
    int num_steps = sizeof(k_steps) / sizeof(k_steps[0]);

    printf("Initial Quick Sort Comparisons: %lld\n\n", sort_comparisons);
    printf("Comparison Results\n\n");
    printf("%-6s %-14s %-14s\n", "K", "Sequential", "Quick + Binary");
    printf("--------------------------------------\n");

    for (int s = 0; s < num_steps; s++) {
        int K = k_steps[s];

        comp_count = 0;
        for (int i = 0; i < K; i++) {
            sequential_search(orig_arr, n, queries[i], 0);
        }
        long long seq_total = comp_count;

        comp_count = 0;
        for (int i = 0; i < K; i++) {
            binary_search(sorted_arr, n, queries[i], 0);
        }
        long long bin_total = sort_comparisons + comp_count;

        printf("%-6d %-14lld %-14lld\n", K, seq_total, bin_total);
    }

    free(orig_arr);
    free(sorted_arr);
    return 0;
}