#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 10
#define EPS 1e-10

// 函数声明
void printMatrix(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
void inputMatrix(double matrix[MAX_SIZE][MAX_SIZE], int *rows, int *cols);
int calculateRank(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
void gaussianElimination(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
int findPivot(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols, int start_row, int col);
void swapRows(double matrix[MAX_SIZE][MAX_SIZE], int row1, int row2, int cols);

int main() {
    double matrix[MAX_SIZE][MAX_SIZE];
    int rows, cols;
    int rank;

    printf("=== 矩阵秩计算程序 ===\n\n");

    // 输入矩阵
    inputMatrix(matrix, &rows, &cols);

    // 显示输入的矩阵
    printf("\n您输入的矩阵为：\n");
    printMatrix(matrix, rows, cols);

    // 计算秩
    rank = calculateRank(matrix, rows, cols);

    // 输出结果
    printf("\n矩阵的秩为：%d\n", rank);

    // 解释结果
    printf("\n解释：\n");
    printf("- 秩表示矩阵中线性无关的行（或列）的最大数量\n");
    printf("- 这个矩阵有 %d 行 %d 列\n", rows, cols);
    printf("- 其中 %d 行（或列）是线性无关的\n", rank);

    // 添加暂停代码
    printf("\n按Enter键退出程序...");
    getchar();  // 清除之前的换行符
    getchar();  // 等待用户按Enter
    return 0;
}

// 输入矩阵
void inputMatrix(double matrix[MAX_SIZE][MAX_SIZE], int *rows, int *cols) {
    int i, j;

    printf("请输入矩阵的行数 (1-%d): ", MAX_SIZE);
    scanf("%d", rows);
    while (*rows <= 0 || *rows > MAX_SIZE) {
        printf("行数必须在 1 到 %d 之间，请重新输入: ", MAX_SIZE);
        scanf("%d", rows);
    }

    printf("请输入矩阵的列数 (1-%d): ", MAX_SIZE);
    scanf("%d", cols);
    while (*cols <= 0 || *cols > MAX_SIZE) {
        printf("列数必须在 1 到 %d 之间，请重新输入: ", MAX_SIZE);
        scanf("%d", cols);
    }

    printf("\n请输入矩阵元素（逐行输入）：\n");
    for (i = 0; i < *rows; i++) {
        printf("第 %d 行 (%d 个元素): ", i + 1, *cols);
        for (j = 0; j < *cols; j++) {
            scanf("%lf", &matrix[i][j]);
        }
    }
}

// 打印矩阵
void printMatrix(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        printf("[");
        for (j = 0; j < cols; j++) {
            printf("%8.3f", matrix[i][j]);
        }
        printf(" ]\n");
    }
}

// 交换两行
void swapRows(double matrix[MAX_SIZE][MAX_SIZE], int row1, int row2, int cols) {
    if (row1 == row2) return;
    
    double temp;
    for (int j = 0; j < cols; j++) {
        temp = matrix[row1][j];
        matrix[row1][j] = matrix[row2][j];
        matrix[row2][j] = temp;
    }
}

// 寻找主元
int findPivot(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols, int start_row, int col) {
    for (int i = start_row; i < rows; i++) {
        if (fabs(matrix[i][col]) > EPS) {
            return i;
        }
    }
    return -1; // 没有找到主元
}

// 高斯消元法
void gaussianElimination(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    int pivot_row = 0;
    
    for (int j = 0; j < cols && pivot_row < rows; j++) {
        // 寻找主元
        int pivot_index = findPivot(matrix, rows, cols, pivot_row, j);
        
        if (pivot_index == -1) {
            continue; // 这一列没有主元，检查下一列
        }
        
        // 交换行，把主元行放到当前位置
        if (pivot_index != pivot_row) {
            swapRows(matrix, pivot_row, pivot_index, cols);
        }
        
        // 主元归一化
        double pivot = matrix[pivot_row][j];
        for (int k = j; k < cols; k++) {
            matrix[pivot_row][k] /= pivot;
        }
        
        // 消去下方元素
        for (int i = pivot_row + 1; i < rows; i++) {
            double factor = matrix[i][j];
            for (int k = j; k < cols; k++) {
                matrix[i][k] -= factor * matrix[pivot_row][k];
            }
        }
        
        pivot_row++;
    }
}

// 计算矩阵的秩
int calculateRank(double matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    // 创建矩阵副本以避免修改原矩阵
    double temp[MAX_SIZE][MAX_SIZE];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            temp[i][j] = matrix[i][j];
        }
    }
    
    // 进行高斯消元
    gaussianElimination(temp, rows, cols);
    
    // 计算非零行的数量（秩）
    int rank = 0;
    for (int i = 0; i < rows; i++) {
        int is_zero_row = 1;
        for (int j = 0; j < cols; j++) {
            if (fabs(temp[i][j]) > EPS) {
                is_zero_row = 0;
                break;
            }
        }
        if (!is_zero_row) {
            rank++;
        }
    }
    
    return rank;
}
