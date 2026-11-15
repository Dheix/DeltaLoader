#include "sw/mod.hpp"
#include "sw/render.hpp"
#include "sw/weather.hpp"
#include "sw/camera.hpp"

SW_MOD("uniform_test")

std::chrono::steady_clock::time_point clock_start;
std::chrono::steady_clock::time_point clock_end;

static void at_frame(void*, void*) {
	clock_end = std::chrono::steady_clock::now();
	float duration[1] = { std::chrono::duration<float>(clock_end - clock_start).count() };
	sw::render::set_uniform("itime", duration, 1);

	sw::camera::ViewStats stats = sw::camera::view_stats();
	sw::camera::Vec3 render_eye = stats.render_eye;
	float position_world[3] = { (float)render_eye.x, (float)render_eye.y, (float)render_eye.z };
	sw::render::set_uniform("cam_pos_world", position_world, 3);

	sw::weather::Sample sample;
	double position_world_d[3] = { render_eye.x, render_eye.y, render_eye.z };
	sw::weather::sample(position_world_d[0], position_world_d[1], position_world_d[2], sample);
	float weather[3] = { sample.fog, sample.rain, sample.wind };
	float wind_dir = sample.wind_angle;
	sw::render::set_uniform("weather", weather, 3);
	sw::render::set_uniform("wind_dir", &wind_dir, 1);
}

void sw_mod_start() {
	sw::mod::log("uniform_test");
	sw::render::watch();
	sw::camera::watch();
	sw::camera::watch_view();
	sw::weather::watch();
	clock_start = std::chrono::steady_clock::now();



	sw::render::on_frame_end(&at_frame, nullptr);
}

void sw_mod_stop() {

}