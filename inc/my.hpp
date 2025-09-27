//  __       __                  __    __  //
// |  \     /  \                |  \  |  \ //
// | $$\   /  $$ __    __       | $$  | $$ //
// | $$$\ /  $$$|  \  |  \      | $$__| $$ //
// | $$$$\  $$$$| $$  | $$      | $$    $$ //
// | $$\$$ $$ $$| $$  | $$      | $$$$$$$$ //
// | $$ \$$$| $$| $$__/ $$      | $$  | $$ //
// | $$  \$ | $$ \$$    $$      | $$  | $$ //
//  \$$      \$$ _\$$$$$$$       \$$   \$$ //
//              |  \__| $$                 //
//               \$$    $$                 //
//                \$$$$$$                  //

#pragma once

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <tuple>
#include <libconfig.h++>
#include <iostream>
#include <string>
#include "RayTracer.hpp"
#include "Light.hpp"
#include "read_cfg.hpp"
#include "math.hpp"

bool is_zero(double x);
int SolveQuadric(double c[3], double s[2]);
int SolveCubic(double c[4], double s[3]);
int SolveQuartic(double c[5], double s[4]);
