/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-raytracer-lucas.giorsetti
** File description:
** ShapeFactory.hpp
*/

#pragma once
#include "AShape.hpp"
#include "ShapeBuilder.hpp"
#include "LightBuilder.hpp"
#include "CamBuilder.hpp"

class ShapeFactory {
    public:
        void build_mickey(std::map<std::string, double> *values, std::vector<AShape *> *obj)
        {
            // { x = -1; y = -6; z = 28; rad = 8; color = { r = 231; g = 0; b = 0; }; } ,
            // { x = -1; y = 7; z = 28; rad = 4; color = { r = 0; g = 0; b = 0; }; } ,
            // { x = -5; y = 10; z = 27; rad = 2; color = { r = 0; g = 0; b = 0; }; } ,
            // { x = 3; y = 10; z = 26; rad = 2; color = { r = 0; g = 0; b = 0; }; }

            // { x = -1; y = 2; z = 26; rad = 1; h = 4; color = { r = 0; g = 0; b = 0; }; }


            Builders::ShapeBuilder *build_S = new Builders::ShpereBuilder;
            Builders::ShapeBuilder *build_C = new Builders::CylinderBuilder;
            double x = (*values)["x"];
            double y = (*values)["y"];
            double z = (*values)["z"];
            double e = (*values)["e"];
            (*values)["r"] = 231;
            (*values)["g"] = 0;
            (*values)["b"] = 0;
            (*values)["rad"] = 2 * e;
            obj->push_back(build_S->getShape(*values));
            (*values)["r"] = 0;
            (*values)["g"] = 0;
            (*values)["b"] = 0;
            (*values)["rad"] = 1 * e;
            (*values)["y"] = y + (3.25 * e);
            (*values)["x"] = x;
            obj->push_back(build_S->getShape(*values));
            (*values)["r"] = 0;
            (*values)["g"] = 0;
            (*values)["b"] = 0;
            (*values)["rad"] = 0.5 * e;
            (*values)["y"] = y + (4 * e);
            (*values)["x"] = x + (1 * e);
            obj->push_back(build_S->getShape(*values));
            (*values)["r"] = 0;
            (*values)["g"] = 0;
            (*values)["b"] = 0;
            (*values)["rad"] = 0.5 * e;
            (*values)["y"] = y + (4 * e);
            (*values)["x"] = x - (1 * e);
            obj->push_back(build_S->getShape(*values));
            (*values)["r"] = 0;
            (*values)["g"] = 0;
            (*values)["b"] = 0;
            (*values)["rad"] = 0.25 * e;
            (*values)["h"] = 4 * e;
            (*values)["x"] = x;
            (*values)["y"] = y + (2 * e);
            obj->push_back(build_C->getShape(*values));
        }
        void factor_shape(std::map<std::string, double> *values, std::vector<AShape *> *obj, std::vector<ILight *> *lights, ILight **ab, RayTracer::Camera *cam)
        {
            // std::cerr << "???" << (*values)["type"]<< std::endl;
            if((*values)["type"] == 0) {
                Builders::ShapeBuilder *build = new Builders::ShpereBuilder;
                obj->push_back(build->getShape(*values));
                return;
            }
            if((*values)["type"] == 1) {
                Builders::ShapeBuilder *build = new Builders::CylinderBuilder;
                obj->push_back(build->getShape(*values));
                return;
            }
            if((*values)["type"] == 2) {
                Builders::ShapeBuilder *build = new Builders::PlaneBuilder;
                obj->push_back(build->getShape(*values));
                return;
            }
            if((*values)["type"] == 3) {
                Builders::ShapeBuilder *build = new Builders::ConeBuilder;
                obj->push_back(build->getShape(*values));
                return;
            }
            if((*values)["type"] == 5) {
                LBuilders::LightBuilder *build = new LBuilders::DlightBuilder;
                lights->push_back(build->getLight(*values));
                return;
            }
            if((*values)["type"] == 6) {
                LBuilders::LightBuilder *build = new LBuilders::AlightBuilder;
                *ab = build->getLight(*values);
                return;
            }
            if((*values)["type"] == 7) {
                CBuilders::CamBuilder *build;
                *cam = build->getCam(*values);
                return;
            }
            if((*values)["type"] == 8) {
                Builders::ShapeBuilder *build = new Builders::SimsBuilder;
                obj->push_back(build->getShape(*values));
            }
            if((*values)["type"] == 9) {
                Builders::ShapeBuilder *build = new Builders::ConeBuilder;
                (*values)["h"] = 1.5 * (*values)["e"];
                (*values)["rad"] = 1 * (*values)["e"];
                obj->push_back(build->getShape(*values));
                (*values)["r"] = (*values)["rr"];
                (*values)["g"] = (*values)["gg"];
                (*values)["b"] = (*values)["bb"];
                (*values)["y"] += (*values)["h"] + 0.3;
                Builders::ShapeBuilder *build2 = new Builders::ShpereBuilder;
                obj->push_back(build2->getShape(*values));

                (*values)["r"] = (*values)["rrr"];
                (*values)["g"] = (*values)["ggg"];
                (*values)["b"] = (*values)["bbb"];

                (*values)["maj"] = 0.7 * (*values)["e"];
                (*values)["min"] = 0.4 * (*values)["e"];
                (*values)["x"] -= 2 * (*values)["e"];
                (*values)["y"] -= 1 * (*values)["e"];

                Builders::ShapeBuilder *build3 = new Builders::TorusBuilder;
                obj->push_back(build3->getShape(*values));
            }
            if((*values)["type"] == 10) {
                Builders::ShapeBuilder *build = new Builders::TorusBuilder;
                obj->push_back(build->getShape(*values));
            }
            if((*values)["type"] == 11) {
                build_mickey(values, obj);
            }
        }
};