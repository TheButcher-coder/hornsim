//
// Created by jagub on 07.12.26.
//
#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <mshio/mshio.h>
#include <Eigen>
#include "structs.h"

#ifndef PROJ_SPEAKER_BEM_H
#define PROJ_SPEAKER_BEM_H

namespace msh = mshio;
namespace py = pybind11;

class speaker_bem {
private:
    msh::MshSpec msh_;
    std::vector<std::array<double, 3>> nodes_;
    std::vector<std::array<std::size_t, 3>> tris_;   // Indizes in nodes_
    std::vector<int> group_;                         // Gruppe pro Dreieck

    std::vector<double> area_;
    std::vector<std::array<double, 3>> norm_;
    std::vector<std::array<double, 3>> cog_;
public:
    speaker_bem();
    speaker_bem(const speaker_bem &);
    speaker_bem(std::string path);

    bool load_mesh(std::string path);
    msh::MshSpec get_mesh_spec();

    double get_area(int i) const;  //returns area of triangle with index i
    std::array<double, 3> get_norm(int i) const;  //returns normal vector of triangle with index i
    std::array<double, 3> get_cog(int i) const;   //returns center of gravity of triangle i

    void calc_area();  //returns area of triangle with index i
    void calc_norm();  //returns normal vector of triangle with index i
    void calc_cog();   //returns center of gravity of triangle i

    ~speaker_bem();
};





/*
*

namespace py = pybind11;

class Counter {
public:
    explicit Counter(int start = 0) : value_(start) {}

    void add(int n) { value_ += n; history_.push_back(n); }
    int value() const { return value_; }

    const std::string& name() const { return name_; }
    void set_name(const std::string& n) { name_ = n; }

    std::vector<int> history() const { return history_; }

private:
    int value_;
    std::string name_ = "counter";
    std::vector<int> history_;
};

PYBIND11_MODULE(example, m) {
    m.doc() = "Beispielmodul mit Counter-Klasse";

    py::class_<Counter>(m, "Counter")
        .def(py::init<int>(), py::arg("start") = 0)
        .def("add", &Counter::add, py::arg("n"))
        .def("history", &Counter::history)
        .def_property_readonly("value", &Counter::value)
        .def_property("name", &Counter::name, &Counter::set_name)
        .def("__repr__", [](const Counter& c) {
            return "<Counter " + c.name() + " value=" + std::to_string(c.value()) + ">";
        });
}
 */
#endif //PROJ_SPEAKER_BEM_H