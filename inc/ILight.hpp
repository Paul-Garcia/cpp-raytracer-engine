/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-raytracer-lucas.giorsetti
** File description:
** ILight.hpp
*/

#pragma once
#include "my.hpp"

class ILight {
    public:
    Math::Vector3D pos;
    Math::Vector3D _color;
    double _ints;
    virtual Math::Vector3D GetColor() = 0;
    virtual Math::Vector3D GetPos() = 0;
    virtual double GetRadiance() = 0;
};