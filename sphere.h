#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "vec3.h"
#include "ray.h"

class Sphere:public Hittable
{
	public:
		Vec3 centerOfSphere;
		double radius;

		/*To find if an ray intersects with an sphere solve the eq system for 
		Sphere x-cx ^ 2 + y-cy ^ 2 + z-cz ^ 2 = R ^ 2,R for radius,cx,cy,cz being coords for center of sphere and x,y,z for point of intersection
		Ray O + Dt = P ,O for origin,D for direction,t for any scalar and P is our Point
		*/


		Sphere(const Vec3& center,double r)
		{
			centerOfSphere = center;
			radius = fmax(0,r);
		}
		
		bool hit(const Ray& r,double ray_tmin,double ray_tmax, HitRecord& rec) const override
		{
			Vec3 cSubO = centerOfSphere - r.origin;
			double a = r.direction.length_squared();
			double b = dotProduct(r.direction, cSubO);
			double c = cSubO.length_squared() - radius * radius;

			double discriminant = b * b - a * c;
			if (discriminant < 0)
			{
				return false;
			}
			
			double sqrtd = sqrt(discriminant);

			// Find the nearest root that lies in the acceptable range.Ensures we get only 1 point for rays that intersect with sphere in 2 places.
			double root = (b - sqrtd) / a;
			if (root <= ray_tmin || ray_tmax <= root) {
				root = (b + sqrtd) / a;
				if (root <= ray_tmin || ray_tmax <= root)
					return false;
			}

			rec.t = root;
			rec.point = r.pointAt(rec.t);
			Vec3 outward_normal = (rec.point - centerOfSphere) / radius;
			rec.setFaceNormal(r, outward_normal);

			return true;
		}
};

#endif