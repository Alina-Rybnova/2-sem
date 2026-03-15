#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

void ep1(float** matrix, int str1, int str2);
void ep2(float* str, float lambda, int m);
void ep3(float* str1, float* str2, float lambda, int m);

int main(void){
    int n;
    scanf("%d", &n);
    
    float** matrix = (float**)malloc(sizeof(float*)*n);
    for(int i = 0; i < n; i++){
        matrix[i] = (float*)malloc(sizeof(float)*n);
        for(int j = 0; j < n; j++){
            scanf("%f", &matrix[i][j]);
        }
    }
    
    float det = 1.0;
    int sign = 1;
    int degenerate = 0;
    
    for(int i = 0; i < n && !degenerate; i++){
        int max_str = i;
        float max_val = fabs(matrix[i][i]);
        
        for(int k = i + 1; k < n; k++){
            if(fabs(matrix[k][i]) > max_val){
                max_val = fabs(matrix[k][i]);
                max_str = k;
            }
        }
        
        if(max_val < 100 * FLT_EPSILON){
            degenerate = 1; 
            det = 0.0;
            continue;
        }
        
        if(max_str != i){
            ep1(matrix, i, max_str);
            sign = -sign;
        }
        
        float pivot = matrix[i][i];
        det *= pivot;
        
        if(fabs(pivot) > 100 * FLT_EPSILON){
            ep2(matrix[i], 1.0/pivot, n);
        }
        
        for(int k = i + 1; k < n; k++){
            if(fabs(matrix[k][i]) > 100 * FLT_EPSILON){
                ep3(matrix[k], matrix[i], -matrix[k][i], n);
            }
        }
    }
    
    if(!degenerate && fabs(det) > 100 * FLT_EPSILON){
        det = det * sign;
    }
    
    printf("%.6f\n", det);
    
    for(int i = 0; i < n; i++){
        free(matrix[i]);
    }

    free(matrix);
    return 0;
}

void ep1(float** matrix, int str1, int str2) {
    if(str1 == str2) return;
    float* x = matrix[str1];
    matrix[str1] = matrix[str2];
    matrix[str2] = x;
}

void ep2(float* str, float lambda, int m) {
    for(int j = 0; j < m; j++) {
        str[j] *= lambda;
    }
}

void ep3(float* str1, float* str2, float lambda, int m) {
    for(int j = 0; j < m; j++) {
        str1[j] += lambda * str2[j];
    }
}
