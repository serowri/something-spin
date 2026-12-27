#include <cmath>
#include <iostream>

#include "hello-spin.hpp"

// Note: font size (row:1.2, column:0.6)(default) -> (0.8, 0.8).

Surface::Surface(std::array<double, 3> ltop, std::array<std::pair<bool, double>, 3> diff, char code): 
	b_dx(diff.at(0).first), b_dy(diff.at(1).first), b_dz(diff.at(2).first), dx(diff.at(0).second), dy(diff.at(1).second), dz(diff.at(2).second), surface_code(code) {
	
	// s init
	double x = ltop.at(0), y = ltop.at(1), z = ltop.at(2);
	for(int i = 0; i < surface_pnums_square; ++i) {
		surface_points.emplace_back(x);
		surface_points.emplace_back(y);
		surface_points.emplace_back(z);
		if (!b_dx) {
			z += dz;
		}else if (!b_dy) {
			x += dx;
		}else if (!b_dz) {
			y += dy;
		}

		if(((i+1)%surface_pnums) == 0) {
			if (!b_dx) {
				y += dy;
				z = ltop.at(2);
			}else if (!b_dy) {
				z += dz;
				x = ltop.at(0);
			}else if (!b_dz) {
				x += dx;
				y = ltop.at(1);
			}
		}

	}
	// s init
}

void Surface::cal_xyz() { 
	const double cosA = std::cos(a), sinA = std::sin(a), cosB = std::cos(b), sinB = std::sin(b), cosC = std::cos(c), sinC = std::sin(c);
	// calculate next step coord :(new_x, new_y, new_z)^T = Rz(c)*Ry(b)*Rx(a)*(x, y ,z)^T
	for(int i = 0; i < surface_pnums_square; ++i) {
		double x = surface_points[3*i]; 
		double y = surface_points[3*i+1]; 
		double z = surface_points[3*i+2];
		double new_x = x; 
		double new_y = (cosA*y - sinA*z);
		double new_z = (sinA*y + cosA*z);
		x = new_x;
		y = new_y;
		z = new_z;
		new_x = (cosB*x + sinB*z);
		new_y = y;
		new_z = (-sinB*x + cosB*z);
		x = new_x;
		y = new_y;
		z = new_z;
		new_x = (cosC*x - sinC*y);
		new_y = (sinC*x + cosC*y);
		new_z = z;
		surface_points[3*i] = new_x;
		surface_points[3*i+1] = new_y; 
		surface_points[3*i+2] = new_z;
	}
}

std::tuple<double, double, double> Surface::cal_ps_xyz(double x, double y, double z) const {
	// calculate projection surface coord
	double p_x = (p_z - z) * (x / (f_z - z));
	double p_y = (p_z - z) * (y / (f_z - z));
	return {p_x, p_y, z}; // (p_x, p_y) & z
}

void Surface::update_surface() {
	// translate projection coord to vector index and update its surface code
	double ps_x, ps_y, ps_z;
	double x_start = -(static_cast<double>(n_pixels) / 2) / ratio;
	double y_start = -x_start;
	
	for(int i = 0; i < surface_pnums_square; ++i) {
		double x = surface_points[3*i]; 
		double y = surface_points[3*i+1]; 
		double z = surface_points[3*i+2];
		std::tie(ps_x, ps_y, ps_z) = this->cal_ps_xyz(x, y, z);
		int target_i = static_cast<int>(std::floor(ratio * (y_start - ps_y))); // y~i floor?
		int target_j = static_cast<int>(std::floor(ratio * (ps_x - x_start))); // x~j
		if (target_i < 0 || target_i > n_pixels-1) {
			std::cout << "out of range: (i, j)"  << "(" << target_i << ", " << target_j << ")" << std::endl;
			return;
		}
		if (target_j < 0 || target_j > n_pixels-1) {
			std::cout << "out of range: (i, j)"  << "(" << target_i << ", " << target_j << ")" << std::endl;
			return;
		}
		if (z > projection_surface[target_i*n_pixels+target_j].z_buffer) {
			projection_surface[target_i*n_pixels+target_j].c_buffer = surface_code;
			projection_surface[target_i*n_pixels+target_j].z_buffer = z;
		}
	}
}


// all
void reset_projection_surface() {
	// reset surface code and depth( = z)
	for (int i = 0; i < projection_surface.size(); ++i) {
		projection_surface[i].c_buffer = ' ';
		projection_surface[i].z_buffer = N_min;
	}
}

// all
void print_cube() { 
	// clear and print surface code
	std::cout << "\033[2J\033[3J\033[1;1H";
	for (int i = 0; i < projection_surface.size(); ++i) {
		std::cout << projection_surface[i].c_buffer;
		if(((i+1)%n_pixels) == 0) {
			std::cout << '\n';
		}
	}
	std::cout << std::flush;
}


int main () {
	std::cout << "\033[2J\033[3J\033[1;1H";
	// init 6 surfaces
	double d = side_len / static_cast<double>(surface_pnums); 

	std::vector<Surface> cube;
	cube.reserve(cube_surface_num);
	cube.emplace_back(Surface({1.0, 1.0, 1.0}, {std::pair<bool, double>{false, 0.0}, {true, -d}, {true, -d}}, '|'));
	cube.emplace_back(Surface({-1.0, 1.0, 1.0}, {std::pair<bool, double>{true, d}, {true, -d}, {false, 0.0}}, '#'));
	cube.emplace_back(Surface({-1.0, 1.0, -1.0}, {std::pair<bool, double>{false, 0.0}, {true, -d}, {true, d}}, '_'));
	cube.emplace_back(Surface({1.0, 1.0, -1.0}, {std::pair<bool, double>{true, -d}, {true, -d}, {false, 0.0}}, '/'));
	cube.emplace_back(Surface({-1.0, 1.0, 1.0}, {std::pair<bool, double>{true, d}, {false, 0.0}, {false, -d}}, '+'));
	cube.emplace_back(Surface({-1.0, -1.0, -1.0}, {std::pair<bool, double>{true, d}, {false, 0.0}, {true, d}}, '-'));

	// init 6 surfaces

	while(true) {
		for(Surface& s: cube) {
			s.cal_xyz();
		}
		
		reset_projection_surface();

		for(Surface& s: cube) {
			s.update_surface();
		}
		
		print_cube();
	}

}
