#pragma once

#include <array>
#include <string>
#include <tuple>
#include <vector>

static constexpr double PI = 3.141592653589793;

static constexpr double N_min = -5.0; // instead of numerical_limits
static constexpr int surface_pnums = 40; // surface pixel numbers
static constexpr int surface_pnums_square = surface_pnums*surface_pnums;
static constexpr int n_pixels = 61;
static constexpr double width = 2.5; // terminal output string numbers, projection surface width
static constexpr double ratio = static_cast<double>(n_pixels) / width;
static constexpr double side_len = 2.0; // side lenght of cube
static constexpr int cube_surface_num = 6;

struct Framebuffer{
    char c_buffer = ' ';
    double z_buffer = N_min;
};

inline std::vector<Framebuffer> projection_surface(n_pixels*n_pixels);

class Surface{
    static constexpr double a = -PI/160, b = PI/320, c = PI/320; // angle parameters (x, y ,z) = (a, b, c)
	static constexpr double p_z = 3.5, f_z = 6.0; // projection surface z, focus point z. (x, y) = (0, 0)
	std::vector<double> surface_points; // xyz*surface_pnums_square points
	char surface_code;
	double dx, dy, dz;
	bool b_dx, b_dy, b_dz;

public:
    Surface(std::array<double, 3> ltop, std::array<std::pair<bool, double>, 3> diff, char code);

    void cal_xyz();
    std::tuple<double, double, double> cal_ps_xyz(double x, double y, double z) const;
    void update_surface();

};

void reset_projection_surface();
void print_cube();
