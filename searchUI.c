#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 定義二維陣列的尺寸
#define ROWS 1000
#define COLS 1000
#define NUM_SEARCHES 100

// 比較函數，用於qsort
int compare_integers(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// 1. 較慢的搜尋演算法：線性搜尋
// 在未排序的二維陣列中逐一搜尋
void linearSearch(int arr[ROWS][COLS], int target, int *found) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (arr[i][j] == target) {
                *found = 1;
                return;
            }
        }
    }
    *found = 0;
}

// 2. 普通的搜尋演算法：優化線性搜尋
// 假設每列已排序，如果目標小於該列第一個元素，則可跳過該列
void optimizedLinearSearch(int arr[ROWS][COLS], int target, int *found) {
    for (int i = 0; i < ROWS; i++) {
        // 優化：如果目標小於該列的第一個元素，則不可能在後面找到，因為陣列已排序
        if (arr[i][0] > target) {
            *found = 0;
            return;
        }
        for (int j = 0; j < COLS; j++) {
            if (arr[i][j] == target) {
                *found = 1;
                return;
            }
        }
    }
    *found = 0;
}

// 3. 較快的搜尋演算法：二元搜尋 (在已排序的二維陣列上)
// 為了進行二元搜尋，我們需要將二維陣列視為一維陣列來排序
void binarySearch(int *arr, int size, int target, int *found) {
    int low = 0;
    int high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            *found = 1;
            return;
        }
        if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    *found = 0;
}

int main() {
    int array[ROWS][COLS];
    int searchTargets[NUM_SEARCHES];
    clock_t start_t, end_t;
    double totalTime_linear = 0.0;
    double totalTime_optimized = 0.0;
    double totalTime_binary = 0.0;

    // 設定隨機種子
    srand(time(NULL));

    // 隨機產生並填充二維陣列
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            array[i][j] = rand() % (ROWS * COLS * 2);
        }
    }

    // 產生100個隨機亂數作為搜尋目標
    for (int i = 0; i < NUM_SEARCHES; i++) {
        searchTargets[i] = rand() % (ROWS * COLS * 2);
    }
    
    // --- 1. 執行線性搜尋並計時 ---
    for (int i = 0; i < NUM_SEARCHES; i++) {
        int found;
        start_t = clock();
        linearSearch(array, searchTargets[i], &found);
        end_t = clock();
        totalTime_linear += (double)(end_t - start_t) / CLOCKS_PER_SEC;
    }

    // --- 2. 執行優化線性搜尋並計時 ---
    // 為了執行優化線性搜尋，我們需要先排序每列
    for (int i = 0; i < ROWS; i++) {
        qsort(array[i], COLS, sizeof(int), compare_integers);
    }
    for (int i = 0; i < NUM_SEARCHES; i++) {
        int found;
        start_t = clock();
        optimizedLinearSearch(array, searchTargets[i], &found);
        end_t = clock();
        totalTime_optimized += (double)(end_t - start_t) / CLOCKS_PER_SEC;
    }

    // --- 3. 執行二元搜尋並計時 ---
    // 為了執行二元搜尋，我們需要將整個二維陣列排序
    int flattenedArray[ROWS * COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            flattenedArray[i * COLS + j] = array[i][j];
        }
    }
    qsort(flattenedArray, ROWS * COLS, sizeof(int), compare_integers);
    for (int i = 0; i < NUM_SEARCHES; i++) {
        int found;
        start_t = clock();
        binarySearch(flattenedArray, ROWS * COLS, searchTargets[i], &found);
        end_t = clock();
        totalTime_binary += (double)(end_t - start_t) / CLOCKS_PER_SEC;
    }

    // 輸出結果，格式化以便Java程式讀取
    printf("線性搜尋\n");
    printf("總時間: %.6f 秒\n", totalTime_linear);
    printf("平均時間: %.6f 秒\n", totalTime_linear / NUM_SEARCHES);
    printf("---分隔線---\n");
    printf("優化線性搜尋\n");
    printf("總時間: %.6f 秒\n", totalTime_optimized);
    printf("平均時間: %.6f 秒\n", totalTime_optimized / NUM_SEARCHES);
    printf("---分隔線---\n");
    printf("二元搜尋\n");
    printf("總時間: %.6f 秒\n", totalTime_binary);
    printf("平均時間: %.6f 秒\n", totalTime_binary / NUM_SEARCHES);

    return 0;
}
