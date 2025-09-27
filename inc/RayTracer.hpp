//  _______                         __                                                       //
// |       \                       |  \                                                      //
// | $$$$$$$\  ______   __    __  _| $$_     ______   ______    _______   ______    ______   //
// | $$__| $$ |      \ |  \  |  \|   $$ \   /      \ |      \  /       \ /      \  /      \  //
// | $$    $$  \$$$$$$\| $$  | $$ \$$$$$$  |  $$$$$$\ \$$$$$$\|  $$$$$$$|  $$$$$$\|  $$$$$$\ //
// | $$$$$$$\ /      $$| $$  | $$  | $$ __ | $$   \$$/      $$| $$      | $$    $$| $$   \$$ //
// | $$  | $$|  $$$$$$$| $$__/ $$  | $$|  \| $$     |  $$$$$$$| $$_____ | $$$$$$$$| $$       //
// | $$  | $$ \$$    $$ \$$    $$   \$$  $$| $$      \$$    $$ \$$     \ \$$     \| $$       //
//  \$$   \$$  \$$$$$$$ _\$$$$$$$    \$$$$  \$$       \$$$$$$$  \$$$$$$$  \$$$$$$$ \$$       //
//                     |  \__| $$                                                            //
//                      \$$    $$                                                            //
//                       \$$$$$$                                                             //

#pragma once
#include "math.hpp"
#include "AShape.hpp"
#include <map>
#include <vector>

namespace RayTracer
{
    class Ray
    {
    public:
        Math::Vector3D vector;
        Math::Point3D origin;
        Ray()
        {
            vector = Math::Vector3D();
            origin = Math::Point3D();
        }
        Ray(Math::Vector3D vect, Math::Point3D ori)
        {
            vector = vect;
            origin = ori;
        }
        Ray(const Ray &ray)
        {
            this->origin = ray.origin;
            this->vector = ray.vector;
        }
        Ray(const Ray &&ray)
        {
            this->origin = std::move(ray.origin);
            this->vector = std::move(ray.vector);
        }
        Ray &operator=(const Ray &ray)
        {
            this->origin = ray.origin;
            this->vector = ray.vector;
            return *this;
        }
        Ray &operator=(const Ray &&ray)
        {
            this->origin = std::move(ray.origin);
            this->vector = std::move(ray.vector);
            return *this;
        }
    };
    class Sphere : virtual public AShape
    {
    public:
        double radius;
        Sphere()
        {
            cos_l = 0;
            center = Math::Point3D();
            radius = 0;
            color = Math::Vector3D();
        }
        Sphere(Math::Point3D cent, double rad, Math::Vector3D col)
        {
            cos_l = 0;
            center =  Math::Point3D(cent._x, cent._y, cent._z);
            radius = rad;
            color = col;
        }
        ~Sphere() = default;
        double hit(RayTracer::Ray ray , bool update_shape);
        void rotate_x(double angle) {}
        void rotate_y(double angle) {}
        void rotate_z(double angle) {}
    };
    class Rectangle3D : virtual public AShape
    {
        public:
            Math::Point3D _bot_l;
            Math::Vector3D _bot_s;
            Math::Vector3D _left_s;
            Rectangle3D(Math::Vector3D left, Math::Vector3D bot, Math::Point3D bot_l)
            {
                this->_bot_l = bot_l;
                this->_bot_s = bot;
                this->_left_s = left;
            }
            Rectangle3D()
            {
                this->_bot_l = Math::Point3D(0, 0, 0);
                this->_bot_s = Math::Vector3D(0, 0, 0);
                this->_left_s = Math::Vector3D(0, 0, 0);
            }
            ~Rectangle3D(){};
            Math::Point3D pointAt(double u, double v)
            {
                return Math::Point3D(this->_bot_l._x + u * this->_bot_s._x + v * this->_left_s._x,
                                    this->_bot_l._y + u * this->_bot_s._y + v * this->_left_s._y,
                                    this->_bot_l._z);
            }
            double hit(RayTracer::Ray ray , bool update_shape);
            void rotate_x(double angle) {}
            void rotate_y(double angle) {}
            void rotate_z(double angle) {}
    };
    class Camera
    {
        public:
            Math::Point3D origin;
            RayTracer::Rectangle3D screen;
            size_t width;
            size_t height;

            Camera()
            {
                this->screen = RayTracer::Rectangle3D();
                this->origin = Math::Point3D();
                this->width = 800;
                this->height = 800;
            }
            Camera(Math::Point3D ori, RayTracer::Rectangle3D scre, size_t _width, size_t _height)
            {
                this->screen = scre;
                this->origin = ori;
                this->width = _width;
                this->height = _height;
            }
            ~Camera() = default;
            Ray ray(double u, double v)
            {
                Math::Point3D screen_p = this->screen.pointAt(u, v);
                Math::Vector3D vector_ray(screen_p._x - this->origin._x, screen_p._y - this->origin._y, screen_p._z - this->origin._z);
                return Ray(vector_ray, this->origin);
            }
    };
    class Plan3d : virtual public AShape
    {
        public:
            Math::Point3D _bot_l;
            Math::Vector3D _normale;
            Plan3d(Math::Vector3D normale, Math::Point3D bot_l, Math::Vector3D col)
            {
                this->_bot_l = bot_l;
                this->_normale = normale;
                this->color = col;
            }
            Plan3d()
            {
                this->_bot_l = Math::Point3D();
                this->_normale = Math::Vector3D();
            }
            ~Plan3d(){};
            double hit(RayTracer::Ray ray , bool update_shape);
            void rotate_x(double angle) {
                double c = cos(angle);
                double s = sin(angle);
                double R[3][3] = {{1, 0, 0},
                                 {0, c, -s},
                                 {0, s, c}};
                _normale._x = abs(R[0][0]*_normale._x + R[0][1]*_normale._y + R[0][2]*_normale._z);
                _normale._y = abs(R[1][0]*_normale._x + R[1][1]*_normale._y + R[1][2]*_normale._z);
                _normale._z = abs(R[2][0]*_normale._x + R[2][1]*_normale._y + R[2][2]*_normale._z);
                return;
            }
            void rotate_y(double angle) {
                double c = cos(angle);
                double s = sin(angle);
                double R[3][3] = {{c, 0, s},
                                 {0, 1, 0},
                                 {-s, 0, c}};
                _normale._x = abs(R[0][0]*_normale._x + R[0][1]*_normale._y + R[0][2]*_normale._z);
                _normale._y = abs(R[1][0]*_normale._x + R[1][1]*_normale._y + R[1][2]*_normale._z);
                _normale._z = abs(R[2][0]*_normale._x + R[2][1]*_normale._y + R[2][2]*_normale._z);
                return;
            }
            void rotate_z(double angle) {
                double c = cos(angle);
                double s = sin(angle);
                double R[3][3] = {{c, -s, 0},
                                 {s, c, 0},
                                 {0, 0, 1}};
                _normale._x = abs(R[0][0]*_normale._x + R[0][1]*_normale._y + R[0][2]*_normale._z);
                _normale._y = abs(R[1][0]*_normale._x + R[1][1]*_normale._y + R[1][2]*_normale._z);
                _normale._z = abs(R[2][0]*_normale._x + R[2][1]*_normale._y + R[2][2]*_normale._z);
                return;
            }
    };
    class Cylinder : virtual public AShape
    {
        public:
            Math::Point3D bottom;
            Math::Point3D top;
            double radius;
            double normale;
            Cylinder()
            {
                bottom = Math::Point3D();
                radius = 0;
                color = Math::Vector3D();
            }
            Cylinder(Math::Point3D bot, double rad, double h, Math::Vector3D col)
            {
                top = bot;
                top._y += h;
                bottom = bot;
                radius = rad;
                color = col;
            }
            ~Cylinder() = default;
            double hit(RayTracer::Ray ray , bool update_shape);
            void rotate_x(double angle) {}
            void rotate_y(double angle) {}
            void rotate_z(double angle) {}
    };
    class Cone3D : virtual public AShape
    {
        public:
            Math::Point3D bottom;
            Math::Point3D top;
            double _height;
            double _radius;
            Cone3D () {
                top = Math::Point3D();
                bottom = Math::Point3D();
                _radius = 0;
                color = Math::Vector3D();
            }
            Cone3D(Math::Point3D c, double height, double radius, Math::Vector3D col) {
                bottom = c;
                _height = height;
                _radius = radius;
                top = c;
                top._y += height;
                color = col;
            }
            double hit(RayTracer::Ray ray , bool update_shape);
            void rotate_x(double angle) {
            }

            void rotate_y(double angle) {
            }

            void rotate_z(double angle) {
            }
    };
    class Sims : virtual public AShape
    {
        public:
            Math::Point3D bottom;
            Math::Point3D top;
            double _height;
            double _radius;
            Sims () {
                top = Math::Point3D();
                bottom = Math::Point3D();
                _radius = 0;
                color = Math::Vector3D();
            }
            Sims(Math::Point3D c, double height, double radius, Math::Vector3D col) {
                bottom = c;
                _height = height;
                _radius = radius;
                top = c;
                top._y += height;
                color = col;
            }
            double hit(RayTracer::Ray ray, bool update_shape);
            void rotate_x(double angle) {
            }
            void rotate_y(double angle) {
            }
            void rotate_z(double angle) {
            }
    };
    class Torus : virtual public AShape
    {
    public:
        double minor;
        double major;
        Torus()
        {
            cos_l = 0;
            center = Math::Point3D();
            minor = 0;
            major = 0;
            color = Math::Vector3D();
        }
        Torus(Math::Point3D cent, double majrad, double minrad, Math::Vector3D col)
        {
            cos_l = 0;
            center =  Math::Point3D(cent._x, cent._y, cent._z);
            minor = minrad;
            major = majrad;
            color = col;
        }
        ~Torus() = default;
        double hit(RayTracer::Ray ray , bool update_shape);
        void rotate_x(double angle) {}
        void rotate_y(double angle) {}
        void rotate_z(double angle) {}
    };
}