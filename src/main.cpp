//  __       __            __            //
// |  \     /  \          |  \           //
// | $$\   /  $$  ______   \$$ _______   //
// | $$$\ /  $$$ |      \ |  \|       \  //
// | $$$$\  $$$$  \$$$$$$\| $$| $$$$$$$\ //
// | $$\$$ $$ $$ /      $$| $$| $$  | $$ //
// | $$ \$$$| $$|  $$$$$$$| $$| $$  | $$ //
// | $$  \$ | $$ \$$    $$| $$| $$  | $$ //
//  \$$      \$$  \$$$$$$$ \$$ \$$   \$$ //

#include "../inc/my.hpp"


void write_color(Math::Vector3D rgb, double light, ILight *ab)
{
    int x = round(round(rgb._x) * light) + (ab->_color._x * ab->_ints);
    int y = round(round(rgb._y) * light) + (ab->_color._y * ab->_ints);
    int z = round(round(rgb._z) * light) + (ab->_color._z * ab->_ints);
    x = (x > round(rgb._x)) ?  round(rgb._x) : (x < 0) ? 0 : x;
    y = (y >  round(rgb._y)) ? round(rgb._y) : (y < 0) ? 0 : y;
    z = (z > round(rgb._z)) ? round(rgb._z) : (z < 0) ? 0 : z;
    std::cout << x << " " << y << " " << z << std::endl;
}


double lights_cos(std::vector<ILight *> lighto, std::vector<AShape *> obj, AShape *temp_shap, RayTracer::Ray r)
{
    double add_cos = 0;
    // std::cerr << obj.size() << std::endl;
    for(int in = 0;  in < lighto.size(); in++) {
        Math::Vector3D l(lighto[in]->pos);

        double r_light = sqrt(pow((temp_shap->intersection._x - l._x),2) + pow((temp_shap->intersection._y - l._y),2) + pow((temp_shap->intersection._z - l._z),2));
        double ints = lighto[in]->_ints / pow(r_light, 2);
        ints = 1;
        Math::Vector3D light_vector = Math::Vector3D(l._x - temp_shap->intersection._x, l._y - temp_shap->intersection._y, l._z - temp_shap->intersection._z);
        RayTracer::Ray ray_dif(light_vector * -1, temp_shap->intersection);
        bool ombre = false;
        ray_dif.vector *= -1;
        for(int ix = 0;  ix < obj.size(); ix++) {
            if(obj[ix] != temp_shap) {
                ombre = (obj[ix]->hit(ray_dif, false) > temp_shap->hit(ray_dif, false) && obj[ix]->hit(ray_dif, false) != -1) ? true : ombre;
            }
        }
        light_vector.normalize();

        double cosi = (r.vector.dot(temp_shap->n_i, light_vector) / temp_shap->n_i.length(temp_shap->n_i) * light_vector.length(light_vector));

        if(typeid(*temp_shap) == typeid(RayTracer::Plan3d))
            cosi *= -1;
            if(typeid(*temp_shap) == typeid(RayTracer::Torus)) {
            cosi = temp_shap->n_i.dot(temp_shap->n_i, light_vector);
        }

        cosi = (cosi < 0) ? 0 : cosi;
        cosi = (ombre == true) ? 0 : cosi;
        add_cos += cosi * ints;
    }
    add_cos = (add_cos < 0) ? 0 : add_cos;
    add_cos = (add_cos > 1) ? 1 : add_cos;
    return add_cos;
}

int main(int ac, char **av) {
    read_file test;


    std::vector<AShape *> obj;
    std::vector<ILight *> lights;
    ILight *ab;
    RayTracer::Camera cam;
    test.get_doc(&obj, &lights, &ab, &cam, av);





    Math::Vector3D f_color(121, 230, 230);
    Math::Vector3D s_color(121, 205, 230);
    Math::Vector3D bg_color(f_color);

    int temp = 0;



    std::cout << "P3\n" << cam.width << " " << cam.height << "\n255" << std::endl;
    for (size_t y = cam.height; y > 0; y--) {
        for (size_t x = 0; x < cam.width; x++) {
            double u = double(x) / double(cam.width -1);
            double v = double(y) / double(cam.height -1);
            RayTracer::Ray r = cam.ray(u, v);

            AShape *temp_shap = obj[0];
            double temp_dist = -1;
            for (int in = 0; in < obj.size(); in++) {
                if(obj[in]->hit(r, true) > 0 && (obj[in]->hit(r, true) <= temp_dist || temp_dist == -1)) {
                    temp_shap = obj[in];
                    temp_dist = obj[in]->hit(r, true);
                }
            }
            if (temp_dist > 0) {
                double add_cos = lights_cos(lights, obj, temp_shap, r);
                write_color(temp_shap->color, add_cos, ab);
            } else {
                write_color(bg_color, 1, ab);
            }



            if (temp >= cam.width) {
                temp = 0;
                bg_color._x = bg_color._x + ((s_color._x - f_color._x) / cam.width);
                bg_color._y = bg_color._y + ((s_color._y - f_color._y) / cam.width);
                bg_color._z = bg_color._z + ((s_color._z - f_color._z) / cam.width);
            }
            temp++;
        }
    }
}
