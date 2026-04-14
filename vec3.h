#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <iostream>
#include <fstream>

class Vec3
{
	public:
		double x;
		double y;
		double z;

		//constructors
		Vec3()
		{
			x = 0;
			y = 0;
			z = 0;
		}
		Vec3(const double& x, const double& y, const double& z)
		{
			this->x = x;
			this->y = y;
			this->z = z;
		}

		//member functions
		
		Vec3 operator-()const //negation
		{
			return Vec3(-x, -y, -z);
		}

		bool operator!=(Vec3& ref) const
		{
			return !((x - ref.x) && (y - ref.y) && (z - ref.z));
		}

		bool operator==(Vec3& ref) const
		{
			return ((x - ref.x) && (y - ref.y) && (z - ref.z));
		}

		Vec3& operator=(const Vec3& ref) //copy with =
		{
			x = ref.x;
			y = ref.y;
			z = ref.z;
			return *this;
		}

		Vec3 operator*(double k) const // scalar multiplication
		{
			return Vec3(x * k, y * k, z * k);
		}

		Vec3 operator/(double k) const // scalar division
		{
			return Vec3(x / k, y / k, z / k);
		}

		Vec3 operator+(const Vec3& ref)const // vector addition
		{
			return Vec3(x + ref.x, y + ref.y, z + ref.z);
		}

		Vec3 operator-(const Vec3& ref)const // vector subtraction
		{
			return Vec3(x - ref.x, y - ref.y, z - ref.z);
		}

		double length() const
		{
			return sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));
		}

		double length_squared() const
		{
			return pow(x, 2) + pow(y, 2) + pow(z, 2);
		}

		void normalize()
		{
			*this = (*this / this->length());
		}

};
Vec3 operator*(double k, const Vec3& ref)
{
	return Vec3(ref.x * k, ref.y * k, ref.z * k);
}

double dotProduct(const Vec3& ref1,const Vec3& ref2)
{
	return (ref1.x * ref2.x) + (ref1.y * ref2.y) +(ref1.z * ref2.z);
}

Vec3 crossProduct(const Vec3& ref1, const Vec3& ref2)
{
	Vec3 vector;
	
	vector.x = (ref1.y * ref2.z - ref1.z * ref2.y);
	vector.y = (ref1.x * ref2.z - ref1.z * ref2.x);
	vector.z = (ref1.x * ref2.y - ref1.y * ref2.x);

	return vector;
}

Vec3 unit_vector(const Vec3& ref)
{
	return ref / ref.length();
}

#endif