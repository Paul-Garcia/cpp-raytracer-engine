/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-raytracer-lucas.giorsetti
** File description:
** Light.hpp
*/

#pragma once
#include "ILight.hpp"

namespace light {
    class DirectionalLight : public ILight {
        public:
            DirectionalLight(Math::Vector3D _pos, Math::Vector3D color, double ints) {
                this->pos = _pos;
                this->_color = color;
                this->_ints = ints;
            }
            DirectionalLight()
            {
                this->pos = Math::Vector3D();
                this->_color = Math::Vector3D();
                this->_ints = 0;
            }
            Math::Vector3D GetColor() {
                return _color;
            }
            Math::Vector3D GetPos() {
                return this->pos;
            }
            double GetRadiance() {
                return _ints;
            }
    };
    class AmbientLight : public ILight {
        public:
            AmbientLight(Math::Vector3D color, double ints) {
                this->pos = Math::Vector3D();
                this->_color = color;
                this->_ints = ints;
            }
            AmbientLight()
            {
                this->pos = Math::Vector3D();
                this->_color = Math::Vector3D();
                this->_ints = 0;
            }
            Math::Vector3D GetColor() {
                return _color;
            }
            Math::Vector3D GetPos() {
                return this->pos;
            }
            double GetRadiance() {
                return _ints;
            }
    };
}

// class AmbientLight : public ILight {
//     public:
//         Math::Vector3D radiance_;

//         AmbientLight(Math::Vector3D radiance) : radiance_(radiance) {}

//         Math::Vector3D GetDirection(Math::Vector3D point) const override {
//             return Math::Vector3D();
//         }

//         Math::Vector3D GetRadiance() const override {
//             return radiance_;
//         }
// };