#ifndef RAY_H
#define RAY_H

#include "vec3.h"

using namespace std;

class Ray
{
    public:
        const Vec3 origin;
        const Vec3 direction;
        
        Ray() {}

        Ray(const Vec3& o, const Vec3& d) : origin(o), direction(d) {}

        Vec3 pointAt(double t) const 
        {
            return origin + (direction * t);
        }
};
#endif RAY_H