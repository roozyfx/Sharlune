#include "render.h"

#include <algorithm>
#include <cstring>
#include <iostream>
#include <thread>

#include "common.h"
#include "render_nodes.h"

/**
 * @file render.cpp
 * @brief Single-threaded and multi-threaded render loops.
 */

void render_single_thread(Camera& camera, Film& film,
                          const RenderNodes* const world) {
  // Render loop
  for (size_t y = 0; y < camera.image_height(); ++y) {
    auto progress = float(y * 100) / static_cast<float>(camera.image_height());
    if ((y % 20) == 0) std::cout << "Progress: " << progress << "%\n";

    DataRow row;
    row.reserve(camera.image_width() * film.num_channels());

    for (size_t x = 0; x < camera.image_width(); ++x) {
      Color pixel_color{camera.sample_pixel_color(x, y, world)};
      camera.write_pixel(std::move(pixel_color), row);
    }

    camera.write_line(std::move(row));
  }

  film.write(camera.data());
}

void render(Camera& camera, Film& film, const RenderNodes* const world) {
  const auto img_height{camera.image_height()};
  const auto img_width{camera.image_width()};
  DataStorage rows(img_height);
  for (auto& row : rows) {
    row.reserve(img_width * film.num_channels());
  }

  const auto hardware_threads{std::thread::hardware_concurrency()};
  auto num_threads{
      std::max<size_t>(1, hardware_threads == 0 ? 1 : hardware_threads)};
  std::cout << num_threads << std::endl;
  std::vector<std::thread> threads;
  threads.reserve(num_threads);

  // Renders the half-open band of rows [start_y, end_y). Each worker owns its
  // own rows, so the shared `rows` buffer needs no locking.
  auto block_render = [&](const size_t start_y, const size_t end_y) {
    for (size_t y = start_y; y < end_y; ++y) {
      DataRow& row = rows[y];
      row.reserve(img_width);
      for (size_t x = 0; x < img_width; ++x) {
        Color pixel_color{camera.sample_pixel_color(x, y, world)};
        camera.write_pixel(std::move(pixel_color), row);
      }
    }
  };

  // Boundaries are computed from the worker index rather than accumulated, so
  // rounding never leaves a gap or an overlap between neighbouring bands.
  for (size_t worker_number = 0; worker_number < num_threads; ++worker_number) {
    const auto start_y{(worker_number * img_height) / num_threads};
    if (start_y >= img_height) break;
    const auto end_y{((worker_number + 1) * img_height) / num_threads};
    threads.emplace_back(std::thread{block_render, start_y, end_y});
  }

  for (auto& thread : threads) {
    if (thread.joinable()) thread.join();
  }

  film.write(rows);
}
