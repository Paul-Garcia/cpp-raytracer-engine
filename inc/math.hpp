//  __       __             __      __        //
// |  \     /  \           |  \    |  \       //
// | $$\   /  $$  ______  _| $$_   | $$____   //
// | $$$\ /  $$$ |      \|   $$ \  | $$    \  //
// | $$$$\  $$$$  \$$$$$$\\$$$$$$  | $$$$$$$\ //
// | $$\$$ $$ $$ /      $$ | $$ __ | $$  | $$ //
// | $$ \$$$| $$|  $$$$$$$ | $$|  \| $$  | $$ //
// | $$  \$ | $$ \$$    $$  \$$  $$| $$  | $$ //
//  \$$      \$$  \$$$$$$$   \$$$$  \$$   \$$ //

#pragma once
#include <iostream>
#include <cmath>

namespace Math
{
    class Vector3D {
        public:
            double _x;
            double _y;
            double _z;
        Vector3D(){
            _x = 0;
            _y = 0;
            _z = 0;
        }
        Vector3D(double x, double y, double z){
            _x = x;
            _y = y;
            _z = z;
        }
        Vector3D(const Vector3D& vect){
            _x = vect._x;
            _y = vect._y;
            _z = vect._z;
        }
        ~Vector3D() = default;
        Vector3D operator=(const Vector3D& vect)
        {
            this->_x = vect._x;
            this->_y = vect._y;
            this->_z = vect._z;
            return *this;
        }
        Vector3D operator+(const Vector3D& vect)
        {
            return Vector3D((_x + vect._x), (_y + vect._y), (_z + vect._z));
        }
        Vector3D operator+=(const Vector3D& vect)
        {
            this->_x = _x + vect._x;
            this->_y = _y + vect._y;
            this->_z = _z + vect._z;
            return *this;
        }
        Vector3D operator-(const Vector3D& vect)
        {
            return Vector3D((_x - vect._x), (_y - vect._y), (_z - vect._z));
        }
        Vector3D operator-=(const Vector3D& vect)
        {
            this->_x = _x - vect._x;
            this->_y = _y - vect._y;
            this->_z = _z - vect._z;
            return *this;
        }
        Vector3D operator*(const Vector3D& vect)
        {
            return Vector3D((_x * vect._x), (_y * vect._y), (_z * vect._z));
        }
        Vector3D operator*(double mul)
        {
            return Vector3D((_x * mul), (_y * mul), (_z * mul));
        }
        Vector3D operator*=(const Vector3D& vect)
        {
            this->_x = _x * vect._x;
            this->_y = _y * vect._y;
            this->_z = _z * vect._z;
            return *this;
        }
        Vector3D operator*=(double mul)
        {
            this->_x = _x * mul;
            this->_y = _y * mul;
            this->_z = _z * mul;
            return *this;
        }
        Vector3D operator/(const Vector3D& vect)
        {
            return Vector3D((_x / vect._x), (_y / vect._y), (_z / vect._z));
        }
        Vector3D operator/(double div)
        {
            return Vector3D((_x / div), (_y / div), (_z / div));
        }
        Vector3D operator/=(const Vector3D& vect)
        {
            this->_x = _x / vect._x;
            this->_y = _y / vect._y;
            this->_z = _z / vect._z;
            return *this;
        }
        Vector3D operator/=(double div)
        {
            this->_x = _x / div;
            this->_y = _y / div;
            this->_z = _z / div;
            return *this;
        }
        double dot(const Vector3D& vect1,const Vector3D& vect2)
        {
            return (vect1._x * vect2._x) + (vect1._y * vect2._y) + (vect1._z * vect2._z);
        }
        void print_vect()
        {
            std::cout << "x:" << _x << " y:" << _y << " z:" << _z << std::endl;
        }
        double length(const Vector3D& vect)
        {
            return sqrt((this->_x * vect._x) + (this->_y * vect._y) + (this->_z * vect._z));
        }
        void normalize()
        {
            double mag = sqrt((this->_x * this->_x) + (this->_y * this->_y) + (this->_z * this->_z));
            if(mag > 0) {
                this->_x /= mag;
                this->_y /= mag;
                this->_z /= mag;
            }
        }
    };

    class Point3D {
        public:
            double _x;
            double _y;
            double _z;

            Point3D(){
                _x = 0;
                _y = 0;
                _z = 0;
            }
            Point3D(double x,double y, double z){
                _x = x;
                _y = y;
                _z = z;
            }
            Point3D(const Point3D& p){
                _x = p._x;
                _y = p._y;
                _z = p._z;
            }
            Point3D(const Point3D&& p){
                _x = std::move(p._x);
                _y = std::move(p._y);
                _z = std::move(p._z);
            }
            Point3D operator=(const Point3D& p){
                _x = p._x;
                _y = p._y;
                _z = p._z;
                return *this;
            }
            Point3D& operator=(Point3D&& p) {
                _x = std::move(p._x);
                _y = std::move(p._y);
                _z = std::move(p._z);
                return *this;
            }
            Point3D operator+(const Vector3D& vect) const {
                return Point3D(_x + vect._x, _y + vect._y, _z + vect._z);
            }
            void print_point()
            {
                std::cout << "x:" << _x << " y:" << _y << " z:" << _z << std::endl;
            }
    };
    class Light
    {
        public:
            Math::Vector3D _color;
            double _intensity;
        Light(Math::Vector3D color, double intensity) {
            this->_color = color;
            this->_intensity = (intensity < 0) ? 0 : (intensity > 1) ? 1 : intensity;
        }
        Light() {
            this->_color = Math::Vector3D(255, 255, 255);
            this->_intensity = 1;
        }
    };
}
