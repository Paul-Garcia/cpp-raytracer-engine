/*
** EPITECH PROJECT, 2022
** B-OOP-400-MAR-4-1-raytracer-lucas.giorsetti
** File description:
** read_cfg.hpp
*/

#include "AShape.hpp"
#include "ShapeFactory.hpp"
#include <libconfig.h++>
#include <iostream>
#include <vector>
#include <map>

class read_file {
    public:
        ShapeFactory _factory;

        void get_list(libconfig::Setting& conf, std::map<std::string, double> *values) {
            for(int index = 0; index < conf.getLength(); index++) {
                if (conf[index].isAggregate() == false) {
                    libconfig::Setting& val = conf[index];
                    if(val.getType() == libconfig::Setting::TypeFloat)
                        (*values)[conf[index].getName()] = val;
                    else
                        (*values)[conf[index].getName()] = int(val);
                } else
                    get_list(conf[index], values);
            }
        }


        void get_doc(std::vector<AShape *> *obj, std::vector<ILight *> *lights, ILight **ab, RayTracer::Camera *cam, char **av) {
            libconfig::Config cfg;
            if(av[1] == NULL)
                exit(84);
            cfg.readFile(av[1]);
            const libconfig::Setting& root = cfg.getRoot();
            const libconfig::Setting& all = root;
            // std::cerr << all[0].getName() << std::endl;
            for(int index = 0; index < all.getLength(); index++) {
                // std::cerr << "-----" << all[index].getName()  << std::endl;
                libconfig::Setting& primi = all[index];
                for(int p = 0; p < primi.getLength(); p++) {
                    libconfig::Setting& shape = primi[p];
                    for(int pi = 0; pi < shape.getLength(); pi++) {
                        libconfig::Setting& list = shape[pi];

                        std::map<std::string, double> values;
                        std::string type = list.getParent().getName();
                        values["type"] = (type == "spheres") ? 0 : (type == "cylinder") ? 1 : (type == "planes") ? 2 : (type == "cone") ? 3 : (type == "directional") ? 5 : (type == "ambiant") ? 6 : (type == "cam") ? 7 : (type == "sims") ? 8 : (type == "desert") ? 9 : (type == "torus") ? 10 : (type == "mickey") ? 11 : -1;
                        get_list(list, &values);
                        _factory.factor_shape(&values, obj, lights, ab, cam);

                    }
                }
            }
        }
};