#ifndef SHAPES_H
#define SHAPES_H

#include "vec3.h"
#include "hittable.h"

class plane: public hittable{
    //normal is assumed to be unit length
    
    public:
        plane(const vec3& normal, const point3& origin) : normal(normal), origin(origin) {}
        double characteristic_dot = dot(normal,origin);

        bool hit(const ray& r, interval ray_t, hit_record& rec) const override{
            vec3 absolute_center = origin - r.origin();
            auto direction_check = dot(normal,r.direction());

            if (direction_check==0)
            {
                return false;
            }

            rec.t = (dot(normal,absolute_center)) / direction_check;
            rec.p = r.at(rec.t);
            vec3 outward_normal = direction_check<0?-normal:normal;
            rec.set_face_normal(r,outward_normal);

            return true;
            
        }
        
    private:
        vec3 normal;
        point3 origin;

};


#endif