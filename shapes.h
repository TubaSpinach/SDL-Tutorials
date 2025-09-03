#ifndef SHAPES_H
#define SHAPES_H

#include "vec3.h"

class shape{
    shape(vec3 origin,float size) : origin(origin),size(size) {}
    public: 
        vec3 origin;
        
    private:
        float size;


};


#endif