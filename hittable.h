#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"

class HitRecord {
    public:
        Vec3 point;
        Vec3 normal;
        double t;
        bool front_face;

        void setFaceNormal(const Ray& r,const Vec3& outward_normal)
        {
            front_face = (dotProduct(outward_normal, r.direction) < 0); // If they are not pointing the same way dot product should be negative
            if (front_face)
            {
                normal = outward_normal;
            }
            else
            {
                normal = -outward_normal;
            }
        }
};

class Hittable {
public:
    virtual bool hit(const Ray& r, double ray_tmin, double ray_tmax, HitRecord& rec) const = 0;
};

#endif