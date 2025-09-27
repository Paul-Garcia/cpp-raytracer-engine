/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-raytracer-lucas.giorsetti
** File description:
** ShapeFactory.hpp
*/

#pragma once
#include "AShape.hpp"
#include <map>
#include <string>

namespace Builders
{
    class ShapeBuilder {
        protected:
            AShape *_shape;
        public:
            virtual ~ShapeBuilder() {}
            AShape *getShape(std::map<std::string, double> values) {
                this->buildColor(values);
                this->buildInfo(values);
                return _shape;
            }
            virtual void buildColor(std::map<std::string, double> values) = 0;
            virtual void buildInfo(std::map<std::string, double> values) = 0;
    };

    class ShpereBuilder : public ShapeBuilder  {
        protected:
            RayTracer::Sphere sph;
        public:
            void buildColor(std::map<std::string, double> values) {
                sph.color._x = values["r"];
                sph.color._y = values["g"];
                sph.color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                sph.center._x = values["x"];
                sph.center._y = values["y"];
                sph.center._z = values["z"];
                sph.radius = values["rad"];
                this->_shape = new RayTracer::Sphere(sph);
            }
    };
    class PlaneBuilder : public ShapeBuilder  {
        protected:
            RayTracer::Plan3d plane;
        public:
            void buildColor(std::map<std::string, double> values) {
                plane.color._x = values["r"];
                plane.color._y = values["g"];
                plane.color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                plane._bot_l._x = values["x"];
                plane._bot_l._y = values["y"];
                plane._bot_l._z = values["z"];
                plane._normale._x = values["nx"];
                plane._normale._y = values["ny"];
                plane._normale._z = values["nz"];
                this->_shape = new RayTracer::Plan3d(plane);
            }
    };
    class CylinderBuilder : public ShapeBuilder  {
        protected:
            RayTracer::Cylinder cyl;
        public:
            void buildColor(std::map<std::string, double> values) {
                cyl.color._x = values["r"];
                cyl.color._y = values["g"];
                cyl.color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                cyl.bottom._x = values["x"];
                cyl.bottom._y = values["y"];
                cyl.bottom._z = values["z"];
                cyl.radius = values["rad"];
                cyl.top = cyl.bottom;
                cyl.top._y += values["h"];
                this->_shape = new RayTracer::Cylinder(cyl);
            }
    };
    class ConeBuilder : public ShapeBuilder  {
        protected:
            RayTracer::Cone3D con;
        public:
            void buildColor(std::map<std::string, double> values) {
                con.color._x = values["r"];
                con.color._y = values["g"];
                con.color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                con.bottom._x = values["x"];
                con.bottom._y = values["y"];
                con.bottom._z = values["z"];
                con._height = values["h"];
                con._radius = values["rad"];
                con.top = con.bottom;
                con.top._y += values["h"];
                this->_shape = new RayTracer::Cone3D(con);
            }
    };
    class LightBuilder : public ShapeBuilder  {
        protected:
            RayTracer::Cone3D con;
        public:
            void buildColor(std::map<std::string, double> values) {
                con.color._x = values["r"];
                con.color._y = values["g"];
                con.color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                con.bottom._x = values["x"];
                con.bottom._y = values["y"];
                con.bottom._z = values["z"];
                con._height = values["h"];
                con._radius = values["rad"];
                con.top = con.bottom;
                con.top._y += values["h"];
                this->_shape = new RayTracer::Cone3D(con);
            }
    };
    class SimsBuilder : public ShapeBuilder  {
        protected:
            RayTracer::Sims con;
        public:
            void buildColor(std::map<std::string, double> values) {
                con.color._x = values["r"];
                con.color._y = values["g"];
                con.color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                con.bottom._x = values["x"];
                con.bottom._y = values["y"];
                con.bottom._z = values["z"];
                con._height = values["h"];
                con._radius = values["rad"];
                con.top = con.bottom;
                con.top._y += values["h"];
                this->_shape = new RayTracer::Sims(con);
            }
    };
    class TorusBuilder : public ShapeBuilder  {
        protected:
            RayTracer::Torus tor;
        public:
            void buildColor(std::map<std::string, double> values) {
                tor.color._x = values["r"];
                tor.color._y = values["g"];
                tor.color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                tor.center._x = values["x"];
                tor.center._y = values["y"];
                tor.center._z = values["z"];
                tor.minor = values["min"];
                tor.major = values["maj"];
                this->_shape = new RayTracer::Torus(tor);
            }
    };
}