/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-raytracer-lucas.giorsetti
** File description:
** ShapeFactory.hpp
*/

#pragma once
#include "ILight.hpp"
#include <map>
#include <string>

namespace CBuilders
{
    class CamBuilder {
        protected:
            RayTracer::Rectangle3D _rect;
        public:
            ~CamBuilder() {}
            RayTracer::Camera getCam(std::map<std::string, double> values) {
                RayTracer::Rectangle3D rec(Math::Vector3D(values["vx"], values["vy"], values["vz"]), Math::Vector3D(values["vvx"], values["vvy"], values["vvz"]), Math::Point3D(values["px"], values["py"], values["pz"]));
                Math::Point3D ori(values["x"], values["y"], values["z"]);
                RayTracer::Camera _cam(ori, rec, values["w"], values["h"]);
                return _cam;
            }
    };
}