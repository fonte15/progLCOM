#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    
    int w, h; // width, height

} Plane;
    

// typedef struct {
    
//     Plane base;
//     int d; // depth
// } Volume;
    

typedef struct {
    
    
    int w, h, d; // width, height, depth
    
    
} Volume;
    
typedef union { //Unions are composed of data types that store each field in the same initial memory position. This means writing over a field will write over other fields.
    
    int i;  //4 bytes
    char c[10]; //10 bytes
    Plane p;  // 8 bytes, 4 bytes for each int
    
} Mix;
    

void print_plane(Plane *p) {
    
    printf("W %d, H %d\n", p->w, p->h);

}

void print_volume(Volume *v) {
    
    printf("W %d, H %d, D %d\n", v->w, v->h, v->d);

}

//Plane* create_plane() {
    //Plane plane = {1, 2};  
    //}

Plane* create_plane() {  
    
    Plane *plane = (Plane*)malloc(sizeof(Plane)); 
    
    plane->w = 1;
    plane->h = 2;

    return plane;
    
}

Plane *new_plane(int w, int h) {
    
    Plane *p = (Plane*)malloc(sizeof(Plane));
    p->w = w;
    p->h = h;
    return p;
    
}
    
Volume *new_volume(Plane *p, int d) {
    
    Volume *v = (Volume*)malloc(sizeof(Volume));
    v->w = p->w;
    v->h = p->h;
    v->d = d;
    return v;
    
}


    

int main() {
    
    //printf("sizeof(Mix)=%u\n", sizeof(Mix)); // The largest member determines the size, so sizeof(Mix) = 10 (because char c[10] is the biggest)
                                            // Remembering that memory is stored in multiples of 4 bytes, sizeof(Mix) could be 12 bytes instead of 10.
                                            // We can change the c field length without allocating more memory, if we change for a multiple of 4 bigger or equal to 8

    Mix m;
    m.p.h = 3;
    m.p.w = 5;
    printf("m.i=%d\n", m.i);
    print_plane(&m.p);
    strcpy(m.c, "Hello!\n");
    printf("%s", m.c); // %s - format for a string

    //Output:
        
        // m.i=5
        // W 5, H 3
        // Hello!

    return 0;
    
    
}
    
    