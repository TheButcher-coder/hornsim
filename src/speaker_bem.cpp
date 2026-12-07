//
// Created by jagub on 07.12.26.
//

#include "speaker_bem.h"

#include <ranges>

speaker_bem::speaker_bem(const speaker_bem &) {}

speaker_bem::speaker_bem(std::string path) {
    if (load_mesh(path)) {
        std::cout << path << " loaded successfully" << std::endl;
    }
    else {
        std::cout << path << " could not be loaded" << std::endl;
    }
    area_ = std::vector<double>(nodes_.size(), 0.0);
    norm_ = std::vector<std::array<double, 3>>(nodes_.size(), {0.0, 0.0, 0.0});
    cog_ = std::vector<std::array<double, 3>>(nodes_.size(), {0.0, 0.0, 0.0});

    calc_area();
}

bool speaker_bem::load_mesh(std::string path) {
    msh::MshSpec spec_;
    try {
        spec_ = msh::load_msh(path);
    } catch (const std::exception& e) {
        std::cerr << "Fehler: " << e.what() << std::endl;
        return false;
    }
        // Tag -> Index 0..N-1
        std::vector<std::size_t> tag_to_idx(spec_.nodes.max_node_tag + 1, 0);
        for (const auto& blk : spec_.nodes.entity_blocks) {
            for (std::size_t n = 0; n < blk.num_nodes_in_block; ++n) {
                tag_to_idx[blk.tags[n]] = nodes_.size();
                nodes_.push_back({blk.data[3 * n], blk.data[3 * n + 1], blk.data[3 * n + 2]});
            }
        }

        for (const auto& blk : spec_.elements.entity_blocks) {
            if (blk.element_type != 2) continue;          // nur 3-Knoten-Dreiecke
            for (std::size_t e = 0; e < blk.num_elements_in_block; ++e) {
                const std::size_t* d = &blk.data[4 * e];  // [Element-Tag, n1, n2, n3]
                tris_.push_back({tag_to_idx[d[1]], tag_to_idx[d[2]], tag_to_idx[d[3]]});
                group_.push_back(static_cast<int>(blk.entity_tag));
            }
        }
    return true;
}

void speaker_bem::calc_area() {
    for (int i=0; i<nodes_.size(); ++i) {
        const auto& a = nodes_[tris_[i][0]];
        const auto& b = nodes_[tris_[i][1]];
        const auto& c = nodes_[tris_[i][2]];

        const double u[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
        const double v[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};

        const double cx = u[1] * v[2] - u[2] * v[1];
        const double cy = u[2] * v[0] - u[0] * v[2];
        const double cz = u[0] * v[1] - u[1] * v[0];

        area_[i] = 0.5 * std::sqrt(cx * cx + cy * cy + cz * cz);
    }
}

void speaker_bem::calc_cog() {
    for (int i=0; i<nodes_.size(); ++i) {
        const auto& a = nodes_[tris_[i][0]];
        const auto& b = nodes_[tris_[i][1]];
        const auto& c = nodes_[tris_[i][2]];

        cog_[i] = {(a[0] + b[0] + c[0]) / 3.0,
                     (a[1] + b[1] + c[1]) / 3.0,
                     (a[2] + b[2] + c[2]) / 3.0};
    }
}

void speaker_bem::calc_norm() {
    for (int i=0; i<nodes_.size(); ++i) {
        const auto& a = nodes_[tris_[i][0]];
        const auto& b = nodes_[tris_[i][1]];
        const auto& c = nodes_[tris_[i][2]];

        const double u[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
        const double v[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};

        double nx = u[1] * v[2] - u[2] * v[1];
        double ny = u[2] * v[0] - u[0] * v[2];
        double nz = u[0] * v[1] - u[1] * v[0];

        const double len = std::sqrt(nx * nx + ny * ny + nz * nz);
        if (len == 0.0) norm_[i] = {0.0, 0.0, 0.0};   // entartetes Dreieck

        norm_[i] = {nx / len, ny / len, nz / len};
    }
}

double speaker_bem::get_area(int i) const {
    return area_[i];
}

std::array<double, 3> speaker_bem::get_cog(int i) const {
    return cog_[i];
}

msh::MshSpec speaker_bem::get_mesh_spec() {
    return msh_;
}

std::array<double, 3> speaker_bem::get_norm(int i) const {
    return norm_[i];
}
