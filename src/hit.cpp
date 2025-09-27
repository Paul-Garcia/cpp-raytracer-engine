#include "../inc/my.hpp"

double RayTracer::Rectangle3D::hit(RayTracer::Ray ray , bool update_shape)
{
    double x = this->_left_s._y * this->_bot_s._z - this->_left_s._z * this->_bot_s._y;
    double y = (-this->_left_s._x) * this->_bot_s._z + this->_left_s._z * this->_bot_s._x;
    double z = this->_left_s._x * this->_bot_s._y - this->_left_s._y * this->_bot_s._x;
    Math::Vector3D normale(x, y, z);
    int res = normale.dot(normale, ray.vector);
    if(res == 0)
        return false;
    return true;
}

double RayTracer::Sphere::hit(RayTracer::Ray ray , bool update_shape)
{
    double a = ray.vector.dot(ray.vector, ray.vector);
    Math::Vector3D o(ray.origin._x, ray.origin._y, ray.origin._z);
    Math::Vector3D cgras(this->center._x, this->center._y, this->center._z);
    Math::Vector3D temp = o - cgras;
    temp *= 2;
    double b = temp.dot(temp, ray.vector);

    Math::Vector3D temp2 = o - cgras;
    double c = temp2.dot(temp2, temp2) - pow(this->radius, 2);

    double d = pow(b, 2) - (4 * a * c);
    double dist;
    if (d > 0)
        dist = ((-b + sqrt(d)) / (2 * a)) < ((-b - sqrt(d)) / (2 * a)) ? ((-b + sqrt(d)) / (2 * a)) : ((-b - sqrt(d)) / (2 * a));
    else if (d == 0)
        dist = -(b / (2 * a));
    else
        return -1;
    if(update_shape == true) {
        Math::Point3D new_point(ray.vector._x * dist, ray.vector._y * dist, ray.vector._z * dist);
        Math::Vector3D n(new_point._x - center._x, new_point._y - center._y, new_point._z - center._z);
        n.normalize();
        this->intersection = new_point;
        this->n_i = n;
    }
    return dist;
}

double RayTracer::Plan3d::hit(RayTracer::Ray ray , bool update_shape)
{
    double denom = this->_normale.dot(this->_normale, ray.vector);
    double add_cos;
    if (denom > 1e-6) {
        Math::Vector3D polo(_bot_l._x - ray.origin._x, _bot_l._y - ray.origin._y, _bot_l._z - ray.origin._z);
        double dist = _normale.dot(polo, _normale) / denom;
        if(update_shape == true) {
            Math::Point3D new_point(ray.vector._x * dist, ray.vector._y * dist, ray.vector._z * dist);
            Math::Vector3D n(_normale);
            n.normalize();
            this->intersection = new_point;
            this->n_i = n;
        } else return -1;
        return dist;
    }
    return -1;
}

double RayTracer::Cylinder::hit(RayTracer::Ray ray , bool update_shape)
{
    Math::Vector3D cylinderAxis(this->top._x - this->bottom._x, this->top._y - this->bottom._y, this->top._z - this->bottom._z);
    Math::Vector3D X(top._x - ray.origin._x, top._y - ray.origin._y, top._z - ray.origin._z);
    double height = top._y - bottom._y;

    double a = pow(ray.vector._x, 2) + pow(ray.vector._z, 2);
    double b = 2 * (ray.origin._x - bottom._x) * ray.vector._x + 2 * (ray.origin._z - bottom._z) * ray.vector._z;
    double c = pow(ray.origin._x - bottom._x, 2) + pow(ray.origin._z - bottom._z, 2) - pow(radius, 2);
    double discriminant = b * b - 4 * a * c;
    double res;

    if (discriminant <= 0) {
        return -1;
    }
    double t1 = (-b - sqrt(discriminant)) / (2 * a);
    double t2 = (-b + sqrt(discriminant)) / (2 * a);
    double h1 = ray.origin._y + t1 * ray.vector._y;
    double h2 = ray.origin._y + t2 * ray.vector._y;
    if (h1 >= bottom._y + height / 2) {
        if (h2 >= bottom._y + height / 2) {
            return -1;
        }
        if(update_shape == true) {
            Math::Point3D new_point(ray.vector._x * t1, ray.vector._y * t1, ray.vector._z * t1);
            Math::Vector3D n(new_point._x - top._x, new_point._y - top._y, new_point._z - top._z);
            n.normalize();
            this->intersection = new_point;
            this->n_i = n;
        }
        return t2;
    }
    if (h1 <= bottom._y - height / 2) {
        if (h2 <= bottom._y - height / 2) {
            return -1;
        }
        if(update_shape == true) {
            Math::Point3D new_point(ray.vector._x * t1, ray.vector._y * t1, ray.vector._z * t1);
            Math::Vector3D n(new_point._x - top._x, new_point._y - top._y, new_point._z - top._z);
            n.normalize();
            this->intersection = new_point;
            this->n_i = n;
        }
        return t2;
    }
    if (t1 < 0 && t2 < 0) {
        return -1;
    }
    if (t1 < 0) {
        if(update_shape == true) {
            Math::Point3D new_point(ray.vector._x * t1, ray.vector._y * t1, ray.vector._z * t1);
            Math::Vector3D n(new_point._x - top._x, new_point._y - top._y, new_point._z - top._z);
            n.normalize();
            this->intersection = new_point;
            this->n_i = n;
        }
        return t2;
    }
    if (t2 < 0) {
        if(update_shape == true) {
            Math::Point3D new_point(ray.vector._x * t1, ray.vector._y * t1, ray.vector._z * t1);
            Math::Vector3D n(new_point._x - top._x, new_point._y - top._y, new_point._z - top._z);
            n.normalize();
            this->intersection = new_point;
            this->n_i = n;
        }
        return t1;
    }
    if(update_shape == true) {
        Math::Point3D new_point(ray.vector._x * t1, ray.vector._y * t1, ray.vector._z * t1);
        Math::Vector3D n(new_point._x - top._x, new_point._y - top._y, new_point._z - top._z);
        n.normalize();
        this->intersection = new_point;
        this->n_i = n;
    }
    return std::min(t1, t2);
}

double RayTracer::Cone3D::hit(RayTracer::Ray ray , bool update_shape)
{
    double k = pow(_radius / _height, 2);
    double a = pow(ray.vector._x, 2) + pow(ray.vector._z, 2) - k * pow(ray.vector._y, 2);
    double b = 2 * (ray.origin._x - bottom._x) * ray.vector._x + 2 * (ray.origin._z - bottom._z) * ray.vector._z - 2 * k * (ray.origin._y - bottom._y) * ray.vector._y;
    double c = pow(ray.origin._x - bottom._x, 2) + pow(ray.origin._z - bottom._z, 2) - k * pow(ray.origin._y - bottom._y, 2);
    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0) return -1;
    double t1 = (-b - sqrt(discriminant)) / (2 * a);
    double t2 = (-b + sqrt(discriminant)) / (2 * a);
    double h1 = ray.origin._y + t1 * ray.vector._y;
    double h2 = ray.origin._y + t2 * ray.vector._y;
    double t = -1;
    if (h1 >= this->bottom._y && h1 <= this->top._y && t1 > 0) {
        t = t1;
    }
    if (h2 >= this->bottom._y && h2 <= this->top._y && t2 > 0) {
        if (t2 < t || t == -1) {
            t = t2;
        }
    }
    if (t != -1 && update_shape == true) {
        Math::Point3D intersectionPoint(t * ray.vector._x, t * ray.vector._y, t * ray.vector._z);
        Math::Vector3D normal(intersectionPoint._x - this->top._x, intersectionPoint._y - this->top._y, intersectionPoint._z - this->top._z);
        normal.normalize();
        this->n_i = normal;
        this->intersection = intersectionPoint;
    }
    return t;
}

double RayTracer::Sims::hit(RayTracer::Ray ray, bool update_shape)
{
    double k = pow(_radius / _height, 2);
    double a = pow(ray.vector._x, 2) + pow(ray.vector._z, 2) - k * pow(ray.vector._y, 2);
    double b = 2 * (ray.origin._x - bottom._x) * ray.vector._x + 2 * (ray.origin._z - bottom._z) * ray.vector._z - 2 * k * (ray.origin._y - bottom._y) * ray.vector._y;
    double c = pow(ray.origin._x - bottom._x, 2) + pow(ray.origin._z - bottom._z, 2) - k * pow(ray.origin._y - bottom._y, 2);
    double discriminant = b * b - 4 * a * c;
    Math::Point3D top2(top._x, top._y + _height, top._z);
    Math::Point3D bottom2(bottom._x, bottom._y + _height, bottom._z);
    double k2 = pow( _radius / _height, 2);
    double a2 = pow(ray.vector._x, 2) + pow(ray.vector._z, 2) - k * pow(ray.vector._y, 2);
    double b2 = 2 * (ray.origin._x - top2._x) * ray.vector._x + 2 * (ray.origin._z - top2._z) * ray.vector._z - 2 * k * (ray.origin._y - top2._y) * ray.vector._y;
    double c2 = pow(ray.origin._x - top2._x, 2) + pow(ray.origin._z - top2._z, 2) - k * pow(ray.origin._y - top2._y, 2);
    double discriminant2 = b2 * b2 - 4 * a2 * c2;
    if (discriminant2 < 0 && discriminant < 0) return -1;
    double t1 = (-b - sqrt(discriminant)) / (2 * a);
    double t2 = (-b + sqrt(discriminant)) / (2 * a);
    double h1 = ray.origin._y + t1 * ray.vector._y;
    double h2 = ray.origin._y + t2 * ray.vector._y;
    double t = -1;
    if (h1 >= this->bottom._y && h1 <= this->top._y && t1 > 0) {
            t = t1;
    }
    if (h2 >= this->bottom._y && h2 <= this->top._y && t2 > 0) {
        if (t == -1 || t2 < t) {
            t = t2;
        }
    }
    double t12 = (-b2 - sqrt(discriminant2)) / (2 * a2);
    double t22 = (-b2 + sqrt(discriminant2)) / (2 * a2);
    double h12 = ray.origin._y + t12 * ray.vector._y;
    double h22 = ray.origin._y + t22 * ray.vector._y;
    if (h12 >= bottom2._y && h12 <= top2._y && t12 > 0) {
        if (t == -1 || t12 < t)
            t = t12;
    }
    if (h22 >= bottom2._y && h22 <= top2._y && t22 > 0) {
        if (t == -1 || t22 < t) {
            t = t22;
        }
    }
    if (t != -1 && update_shape == true) {
        Math::Point3D intersectionPoint(t * ray.vector._x, t * ray.vector._y, t * ray.vector._z);
        if (t == t22 || t == t12) {
            Math::Vector3D normal(intersectionPoint._x - bottom2._x, intersectionPoint._y - bottom2._y, intersectionPoint._z - bottom2._z);
            normal.normalize();
            this->n_i = normal;
            this->intersection = intersectionPoint;
        }
        else {
            Math::Vector3D normal(intersectionPoint._x - top._x, intersectionPoint._y - top._y, intersectionPoint._z - top._z);
            normal.normalize();
            this->n_i = normal;
            this->intersection = intersectionPoint;
        }
    }
    return t;
}

double RayTracer::Torus::hit(RayTracer::Ray ray , bool update_shape)
{
    Math::Vector3D origin(ray.origin._x - center._x, ray.origin._y - center._y, ray.origin._z - center._z);
    double a = ray.vector.dot(ray.vector, ray.vector);
    double b = pow(origin._x, 2) + pow(origin._y, 2) + pow(origin._z, 2) - pow(major, 2) - pow(minor, 2);
    double c = origin._x * ray.vector._x + origin._y * ray.vector._y + origin._z * ray.vector._z;
    double d = 4 * pow(major, 2);

    double A = pow(b, 2) - d * (pow(minor, 2) - pow(origin._y, 2));
    double B = 4 * c * b + 2 * d * origin._y * ray.vector._y;
    double C = 2 * a * b + 4 * pow(c, 2) + d * pow(ray.vector._y, 2);
    double D = 4 * a * c;
    double E = pow(a, 2);
    double sol[4] = {-1, -1, -1, -1};
    double coeff[5] = {A, B, C ,D ,E};
    int num = SolveQuartic(coeff, sol);
    double t = -1;
    if (num == 0) return -1;
    for (int i = 0; i < num; i++) {
        if ((t == -1 && sol[i] > 0) || (sol[i] > 0 && sol[i] < t)) {
            t = sol[i];
        }
    }
    if (t != -1 && update_shape == true) {
        Math::Point3D intersectionPoint(t * ray.vector._x, t * ray.vector._y, t * ray.vector._z);
        double p = pow(intersectionPoint._x, 2) + pow(intersectionPoint._y, 2) + pow(intersectionPoint._z, 2);
        double m = pow(major, 2) + pow(minor, 2);
        Math::Vector3D normal((intersectionPoint._x - center._x), (intersectionPoint._y - center._y), (intersectionPoint._z - center._z));
        normal.normalize();
        this->n_i = normal;
        this->intersection = intersectionPoint;
    }
    return t;
}