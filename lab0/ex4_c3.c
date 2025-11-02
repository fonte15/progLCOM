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
    


void print_plane(Plane *p) {
    
    printf("W %d, H %d\n", p->w, p->h);

}

void print_volume(Volume *v) {
    
    printf("W %d, H %d, D %d\n", v->w, v->h, v->d);

}

//Plane* create_plane() {
    //Plane plane = {1, 2};  //has a undefined behavior because we're returning a pointer to a local variable inside create_plane()
    //return &plane;            // after create_plane() finishes execution, plane is destroyed
    //}

Plane* create_plane() {  //by using this way, we allocate Plane on the heap so it can be used after create_plane() returns
    
    Plane *plane = (Plane*)malloc(sizeof(Plane)); //malloc ensures that memory stays valid
    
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
    
    Plane p = {5, 2};
    Volume v = {p.w, p.h, 3}; // it will have to change p to p.w and p.h for width and height
    print_plane(&p);
    print_plane((Plane *) &v);
    print_volume(&v);
    return 0;
    
    
}
    
    