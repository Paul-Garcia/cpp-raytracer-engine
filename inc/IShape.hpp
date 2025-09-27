//  ______   ______   __                                      //
// |      \ /      \ |  \                                     //
//  \$$$$$$|  $$$$$$\| $$____    ______    ______    ______   //
//   | $$  | $$___\$$| $$    \  |      \  /      \  /      \  //
//   | $$   \$$    \ | $$$$$$$\  \$$$$$$\|  $$$$$$\|  $$$$$$\ //
//   | $$   _\$$$$$$\| $$  | $$ /      $$| $$  | $$| $$    $$ //
//  _| $$_ |  \__| $$| $$  | $$|  $$$$$$$| $$__/ $$| $$$$$$$$ //
// |   $$ \ \$$    $$| $$  | $$ \$$    $$| $$    $$ \$$     \ //
//  \$$$$$$  \$$$$$$  \$$   \$$  \$$$$$$$| $$$$$$$   \$$$$$$$ //
//                                       | $$                 //
//                                       | $$                 //
//                                        \$$                 //

#pragma once
#include "math.hpp"

namespace RayTracer{
    class Ray;
}

class IShape {
    public:
        virtual ~IShape() = default;
        virtual double hit(RayTracer::Ray ray , bool update_shape) = 0;
        virtual void rotate_x(double angle) = 0;
        virtual void rotate_y(double angle) = 0;
        virtual void rotate_z(double angle) = 0;
};