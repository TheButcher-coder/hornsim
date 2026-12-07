//
// Created by jagub on 07.12.26.
//


#ifndef PROJ_KERNELS_H
#define PROJ_KERNELS_H
#include <complex>
#include <vector>
#include <math.h>

const double pi = M_PI;


class kernels {
private:


public:
    kernels();
    ~kernels()=default;

    std::complex<double> green(double r, double k);
    std::complex<double> dgreen(double r, double k);
    std::complex<double> dgreen_dn(double r, double k, std::vector<std::array<double, 3>> ny);
    std::complex<double> green_smooth(double r, double k);
};


#endif //PROJ_KERNELS_H