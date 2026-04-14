#include <iostream>
#include <fstream>
#include <vector>
#include "ray.h"
#include "vec3.h"
#include "sphere.h"
#include "hittable.h"
#include "hittable_list.h"
#include <limits>

using namespace std;

Vec3 ray_color(const Ray& r , const Hittable& world)
{
    const double infinity = numeric_limits<double>::infinity();
    const double pi = 3.1415926535897932385;
    HitRecord rec;
    if (world.hit(r, 0, infinity, rec)) {
        return 0.5 * (rec.normal + Vec3(1, 1, 1));
    }
    

    const Vec3 dir = unit_vector(r.direction); //Setting sky gradient colors
    const double a = 0.5 * (dir.y + 1.0);
    return (1.0 - a) * Vec3(1.0, 1.0, 1.0) + a * Vec3(0.5, 0.7, 1.0);
}

void WriteToFile(const int height,const int width,vector<Vec3>& buffer)
{
    ofstream file("example.ppm");  // open file

    if (file.is_open())
    {
        file << "P3\n" << width << " " << height << "\n255\n";
        for (int y = 0; y < height; y++)
        {
            clog << y + 1 << ". line drawn" << endl;
            for (int x = 0; x < width; x++)
            {
                const Vec3& color = buffer[y * width + x];
                file << static_cast<int>(color.x * 255.99) << " " << static_cast<int>(color.y * 255.99) << " " << static_cast<int>(color.z * 255.99) << '\n';
            }
        }
        clog << "Done";
        file.close();
    }
    else
    {
        clog << "Failed to open file.\n";
    }
}

int main() {
    HittableList world;

    world.add(make_shared<Sphere>(Vec3(0, 0, -1), 0.5));
    world.add(make_shared<Sphere>(Vec3(0, -100.5, -1), 100));

    int height = 200;
    int width = 400;
    Vec3 origin(0, 0, 0);
    Vec3 lower_left_corner(-2.0, -1.0, -1.0);
    Vec3 horizontal(4.0, 0.0, 0.0);
    Vec3 vertical(0.0, 2.0, 0.0);

    clog << "Height:" << height << " " << "Width:" << width << endl;
    vector<Vec3> buffer(height*width);
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            double v = double(height-y) / height;
            double u = double(x) / width;
            Ray r(origin, lower_left_corner + v * vertical + u * horizontal);
            Vec3 col = ray_color(r,world);
            buffer[y * width + x] = col;
        }
    }

    WriteToFile(height, width, buffer);
    return 0;
}