//
// Created by jagub on 07.12.26.
//

#include "kernels.h"

std::complex<double> kernels::green(double r, double k) {
    std::complex<double> ikr(0, k*r);
    return std::exp(ikr)/(4*pi*r);
}

std::complex<double> kernels::dgreen(double r, double k) {
    std::complex<double> ikr(0, k*r);
    return std::exp(ikr)*(ikr-std::complex<double>{1.0, 0.0})/(4*pi*r*r);
}

std::complex<double> kernels::dgreen_dn(double r, double k, std::vector<std::array<double, 3>> ny) {
        std::vector<std::array<double, 3>> ny;
}
