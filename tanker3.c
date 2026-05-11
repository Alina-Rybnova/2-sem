#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "lodepng.h"

typedef struct {
    int *x, *y;
    int front, rear, capacity;
} Queue;

Queue* queue_create(int capacity) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->x = (int*)malloc(capacity * sizeof(int));
    q->y = (int*)malloc(capacity * sizeof(int));
    q->front = 0;
    q->rear = -1;
    q->capacity = capacity;
    return q;
}

void queue_free(Queue *q) {
    free(q->x);
    free(q->y);
    free(q);
}

int queue_is_empty(Queue *q) {
    return q->front > q->rear;
}

void queue_push(Queue *q, int x, int y) {
    q->rear++;
    q->x[q->rear] = x;
    q->y[q->rear] = y;
}

void queue_pop(Queue *q, int *x, int *y) {
    *x = q->x[q->front];
    *y = q->y[q->front];
    q->front++;
}

int bfs_fill(unsigned char* gray, unsigned char* visited, 
             int start_x, int start_y, unsigned width, unsigned height, 
             unsigned threshold, Queue *q) {
    
    const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
    const int dy[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    
    int count = 0;
    
    queue_push(q, start_x, start_y);
    visited[start_y * width + start_x] = 1;
    
    while (!queue_is_empty(q)) {
        int x, y;
        queue_pop(q, &x, &y);
        count++;
        
        for (int dir = 0; dir < 8; dir++) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            
            if (nx < 0 || nx >= (int)width || ny < 0 || ny >= (int)height)
                continue;
            
            int idx = ny * width + nx;
            
            if (visited[idx] || gray[idx] < threshold)
                continue;
            
            visited[idx] = 1;
            queue_push(q, nx, ny);
        }
    }
    
    return count;
}

unsigned char* load_png(const char* filename, unsigned int* width, unsigned int* height) {
    unsigned char* image = NULL;
    int error = lodepng_decode32_file(&image, width, height, filename);
    if(error != 0) {
        printf("error %u: %s\n", error, lodepng_error_text(error));
    }
    return image;
}

void write_png(const char* filename, const unsigned char* image, unsigned width, unsigned height) {
    unsigned char* png;
    long unsigned int pngsize;
    int error = lodepng_encode32(&png, &pngsize, image, width, height);
    if(error == 0) {
        lodepng_save_file(png, pngsize, filename);
    } else {
        printf("error %u: %s\n", error, lodepng_error_text(error));
    }
    free(png);
}

int main(void) {
    const char* filename = "photo.png";
    unsigned int width, height;
    
    unsigned char* picture = load_png(filename, &width, &height);
    if (picture == NULL) {
        printf("Problem reading picture from the file %s. Error.\n", filename);
        return -1;
    }

    int bw_size = width * height;
    
    unsigned char* bw_pic = (unsigned char*)malloc(bw_size * sizeof(unsigned char));
    unsigned char* visited = (unsigned char*)calloc(bw_size, sizeof(unsigned char));
    
    for (int i = 0; i < bw_size; i++) {
        bw_pic[i] = (picture[i*4] + picture[i*4+1] + picture[i*4+2]) / 3;
    }
    
    Queue *q = queue_create(bw_size);
    
    unsigned threshold = 180;
    int tanker_count = 0;
    unsigned start_x = width / 3;
    
    for (unsigned y = 0; y < height; y++) {
        for (unsigned x = start_x; x < width; x++) {
            int idx = y * width + x;
            if (!visited[idx] && bw_pic[idx] >= threshold) {
                int cluster_size = bfs_fill(bw_pic, visited, x, y, width, height, threshold, q);
                if (cluster_size >= 3 && cluster_size <= 100) {
                    tanker_count++;
                }
            }
        }
    }
    
    printf("%d", tanker_count);
    
    queue_free(q);
    free(bw_pic);
    free(visited);
    free(picture);
    
    return 0;
}