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

namespace LBuilders
{
    class LightBuilder {
        protected:
            ILight *_light;
        public:
            virtual ~LightBuilder() {}
            ILight *getLight(std::map<std::string, double> values) {
                this->buildColor(values);
                this->buildInfo(values);
                return _light;
            }
            virtual void buildColor(std::map<std::string, double> values) = 0;
            virtual void buildInfo(std::map<std::string, double> values) = 0;
    };

    class DlightBuilder : public LightBuilder  {
        protected:
            light::DirectionalLight dir_l;
        public:
            void buildColor(std::map<std::string, double> values) {
                dir_l._color._x = values["r"];
                dir_l._color._y = values["g"];
                dir_l._color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                dir_l.pos._x = values["x"];
                dir_l.pos._y = values["y"];
                dir_l.pos._z = values["z"];
                dir_l._ints = values["i"];
                this->_light = new light::DirectionalLight(dir_l);
            }
    };
    class AlightBuilder : public LightBuilder  {
        protected:
            light::AmbientLight ab_l;
        public:
            void buildColor(std::map<std::string, double> values) {
                ab_l._color._x = values["r"];
                ab_l._color._y = values["g"];
                ab_l._color._z = values["b"];
            }
            void buildInfo(std::map<std::string, double> values) {
                ab_l.pos._x = 0;
                ab_l.pos._y = 0;
                ab_l.pos._z = 0;
                ab_l._ints = values["i"];
                this->_light = new light::AmbientLight(ab_l);
            }
    };
}