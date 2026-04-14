#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "hittable.h"

#include <memory>
#include <vector>

using namespace std;

class HittableList : public Hittable
{
	public:
		vector<shared_ptr<Hittable>> objectVector;

		HittableList() {};

		HittableList(shared_ptr<Hittable> t)
		{
			objectVector.push_back(t);
		}

		void clear() 
		{ 
			objectVector.clear(); 
		}

		void add(shared_ptr<Hittable> t) 
		{
			objectVector.push_back(t);
		}

		bool hit(const Ray& r, double ray_tmin, double ray_tmax, HitRecord& rec) const override
		{
			HitRecord temp_rec;
			bool hit_anything = false;
			double closest_so_far = ray_tmax;

			for (const shared_ptr<Hittable>& t : objectVector) { 
				if (t->hit(r, ray_tmin, closest_so_far, temp_rec)) { //Makes sure we get only the closest hit
					hit_anything = true;
					closest_so_far = temp_rec.t;
					rec = temp_rec;
				}
			}

			return hit_anything;
		}
};












#endif