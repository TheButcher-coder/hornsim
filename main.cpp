#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <mshio/mshio.h>
#include "src/structs.h"


namespace py = pybind11;
namespace msh = mshio;

/**
 *
 * @param points vector of point objects
 * @param tris vector of triangle objects
 * @param frequencies vector of frequencies to be simulated
 * @param points_meas vector of points to be measured
 *
 * @return a vector of frequencies at the measured points
 */
std::vector<double> run(std::vector<point> points, std::vector<tri> tris, std::vector<double> frequencies, std::vector<point> points_meas) {

    return {};
}

void read_mesh(std::string path) {
    msh::MshSpec spec = msh::load_msh(path);
    std::cout << "Reading mesh from " << path << std::endl;
    auto test = spec.elements;
    auto test_2 = spec.nodes;
    return;
}


PYBIND11_MODULE(proj, m) {
    m.def("run", &run,
      py::arg("points"), py::arg("tris"),
      py::arg("frequencies"), py::arg("points_meas"));

    m.def("read_mesh", &read_mesh,
        py::arg("path"));
}

int main() {
    read_mesh("/home/jagub/Dokumente/Uni/SC/num/proj/files");
    return 0;
}