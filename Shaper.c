/*
 * ================================================================
 *  File:        Cell_aut.c
 *  Author:      Modestino Carbone
 *  Created on:  10/09/2025
 *  Last update: 13/09/2025
 *
 *  Description:
 *      Shaper is a 3D file (.obj) manipulator
 *
 * ================================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Shape struct type
typedef struct shape {
    int *vertex;
    int vertex_num;
    int vert_string_num;
    float *x;
    float *y;
    float *z;
} shape_t;

// Mesh struct type
typedef struct mesh{
    shape_t *shapes;
    int shape_num;
} mesh_t;

// Allocate vertex, vertex number ecc..
void allocate_vertex(shape_t *shape, int vertex_num, int vert_string_num) {
    
    shape->vertex_num = vertex_num;
    shape->x = malloc(vertex_num * sizeof(float));
    shape->y = malloc(vertex_num * sizeof(float));
    shape->z = malloc(vertex_num * sizeof(float));
    shape->vert_string_num = vert_string_num;
    shape->vertex = malloc(vert_string_num * sizeof(int));
    
    if (!shape->x || !shape->y || !shape->z || !shape->vertex) {
          perror("malloc failed");
          exit(EXIT_FAILURE);
    }
    
}

// Free vertex
void free_vertex(shape_t *shape) {
    
    free(shape->x);
    free(shape->y);
    free(shape->z);
    shape->x = shape->y = shape->z = NULL;
    shape->vertex = NULL;
    
}

// Cube constructor
void new_cube(mesh_t *shape, float len, float x, float y, float z){

    shape->shape_num++;
    shape->shapes = realloc(shape->shapes, shape->shape_num * sizeof(shape_t));
    
    shape_t *cube = &shape->shapes[shape->shape_num - 1];
    
    // Allocate vertex
    allocate_vertex(cube, 8, 36);
    
     // Cube coordinates
     cube->x[0] = x + len/2;  cube->y[0] = y + len/2;  cube->z[0] = z - len/2;
     cube->x[1] = x + len/2;  cube->y[1] = y - len/2;  cube->z[1] = z - len/2;
     cube->x[2] = x - len/2;  cube->y[2] = y - len/2;  cube->z[2] = z - len/2;
     cube->x[3] = x - len/2;  cube->y[3] = y + len/2;  cube->z[3] = z - len/2;

     cube->x[4] = x - len/2;  cube->y[4] = y + len/2;  cube->z[4] = z + len/2;
     cube->x[5] = x + len/2;  cube->y[5] = y + len/2;  cube->z[5] = z + len/2;
     cube->x[6] = x + len/2;  cube->y[6] = y - len/2;  cube->z[6] = z + len/2;
     cube->x[7] = x - len/2;  cube->y[7] = y - len/2;  cube->z[7] = z + len/2;

    
    int indices[36] = {
        1,2,4, 2,3,4,
        6,5,8, 6,8,7,
        2,6,7, 2,1,6,
        4,8,5, 4,3,8,
        2,7,8, 2,8,3,
        4,6,1,  4,5,6
    };
    
    memcpy(cube->vertex, indices, 36 * sizeof(int));
}

// Print cube file
int save_mesh(char *str, mesh_t tot_shape){
    
    FILE *fp;
    fp = fopen(str, "w");
    if (fp == NULL) {
       perror("Error opening file");
       return 0;
    }
    
    // Vertex counter
    int count = 1;
    fprintf(fp, "# 3D shape originated by Shaper.c\n");
    
    for (int i = 0; i < tot_shape.shape_num; i++) {
        
        // Iterate vertex
        for (int j = 0; j < tot_shape.shapes[i].vertex_num; j++) {
            fprintf(fp, "v %.3f %.3f %.3f\n",
                    tot_shape.shapes[i].x[j],
                    tot_shape.shapes[i].y[j],
                    tot_shape.shapes[i].z[j]);
        }
        
        // Create faces
        for (int j = 0; j < tot_shape.shapes[i].vert_string_num-1; j=j+3) {
            fprintf(fp, "f %d %d %d\n",
                    tot_shape.shapes[i].vertex[j] + (count - 1) ,
                    tot_shape.shapes[i].vertex[j+1] +  (count - 1),
                    tot_shape.shapes[i].vertex[j+2] +  (count - 1));
        }
        
        count += tot_shape.shapes[i].vertex_num;
        free_vertex(&tot_shape.shapes[i]);
        
    }

    // close file
    fclose(fp);
    
    return 1;
    
}

// Initialize
void initialize_env(mesh_t *mesh){
    
    mesh->shape_num = 0;
    mesh->shapes = NULL;
    
}

// Main
int main(void){
    
    // Create a mesh object
    mesh_t mesh;
    
    // Initialize a mesh
    initialize_env(&mesh);

    // Create two cubes
    new_cube(&mesh, 1, 0, 0, 0);
    new_cube(&mesh, 1, 1.f + 0.1, 0, 0);
    
    // Save .obj file
    save_mesh("cube.obj", mesh);
    
    return 0;
    
}
