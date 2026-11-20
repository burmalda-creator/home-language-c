#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long swaps = 0;

void fill_array(int *a, int n) {
    for (int i = 0; i < n; i++) {
        a[i] = rand();
    }
}

void copy_array(int *from, int *to, int n) {
    for (int i = 0; i < n; i++) {
        to[i] = from[i];
    }
}

void bubble_sort(int *a, int n) {
    int changed;
    int k = n - 1;
    do {
        changed = 0;
        for (int j = 0; j < k; j++) {
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
                swaps++;
                changed = 1;
            }
        }
        k--;
    } while (changed && k > 0);
}

void insertion_sort(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0 && a[j - 1] > a[j]) {
            int tmp = a[j];
            a[j] = a[j - 1];
            a[j - 1] = tmp;
            swaps++;
            j--;
        }
    }
}

void merge(int *a, int *tmp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) {
        tmp[k++] = a[i++];
    }
    while (j <= right) {
        tmp[k++] = a[j++];
    }

    for (k = left; k <= right; k++) {
        a[k] = tmp[k];
        swaps++;
    }
}

void merge_sort(int *a, int *tmp, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort(a, tmp, left, mid);
    merge_sort(a, tmp, mid + 1, right);
    merge(a, tmp, left, mid, right);
}

int main() {
    int sizes[4] = {10, 1000, 10000, 100000};
    double times[4][3];
    long long counts[4][3];

    srand(time(NULL));

    for (int s = 0; s < 4; s++) {
        int n = sizes[s];

        int *orig = (int *)malloc(n * sizeof(int));
        int *work = (int *)malloc(n * sizeof(int));
        int *tmp = (int *)malloc(n * sizeof(int));
        if (orig == NULL || work == NULL || tmp == NULL) {
            printf("Ошибка выделения памяти\n");
            return 1;
        }

        fill_array(orig, n);

        int repeats = 1;
        if (n == 10) repeats = 10000;
        else if (n == 1000) repeats = 100;

        clock_t start, end;

        start = clock();
        for (int r = 0; r < repeats; r++) {
            copy_array(orig, work, n);
            swaps = 0;
            bubble_sort(work, n);
        }
        end = clock();
        times[s][0] = (double)(end - start) / CLOCKS_PER_SEC / repeats;
        counts[s][0] = swaps;

        start = clock();
        for (int r = 0; r < repeats; r++) {
            copy_array(orig, work, n);
            swaps = 0;
            insertion_sort(work, n);
        }
        end = clock();
        times[s][1] = (double)(end - start) / CLOCKS_PER_SEC / repeats;
        counts[s][1] = swaps;

        start = clock();
        for (int r = 0; r < repeats; r++) {
            copy_array(orig, work, n);
            swaps = 0;
            merge_sort(work, tmp, 0, n - 1);
        }
        end = clock();
        times[s][2] = (double)(end - start) / CLOCKS_PER_SEC / repeats;
        counts[s][2] = swaps;

        free(orig);
        free(work);
        free(tmp);
    }

    printf("\nTime, sec\n");
    printf("+----------+--------------+--------------+--------------+\n");
    printf("| Size     | Bubble       | Insertion    | Merge        |\n");
    printf("+----------+--------------+--------------+--------------+\n");
    for (int s = 0; s < 4; s++) {
        printf("| %-8d | %-12.9f | %-12.9f | %-12.9f |\n",
               sizes[s], times[s][0], times[s][1], times[s][2]);
    }
    printf("+----------+--------------+--------------+--------------+\n");

    printf("\nSwaps (for merge - writes to array)\n");
    printf("+----------+--------------+--------------+--------------+\n");
    printf("| Size     | Bubble       | Insertion    | Merge        |\n");
    printf("+----------+--------------+--------------+--------------+\n");
    for (int s = 0; s < 4; s++) {
        printf("| %-8d | %-12lld | %-12lld | %-12lld |\n",
               sizes[s], counts[s][0], counts[s][1], counts[s][2]);
    }
    printf("+----------+--------------+--------------+--------------+\n");

    return 0;
}
