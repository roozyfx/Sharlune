#include <cstdlib>
#include <iostream>
#include <memory>
#include <print>
#include <utility>

#include "configuration.h"
#include "exr_image.h"
#include "film.h"
#include "pinhole_camera.h"
#include "ppm_image.h"
#include "render.h"
#include "scene.h"
#include "types.h"

/**
 * @file main.cpp
 * @brief Application entry point: configure, build the scene, render, save.
 */

/**
 * @brief Renders the scene described by the configuration file.
 *
 * Loads the configuration, builds the scene and the camera, selects the output
 * format, and runs the multi-threaded render.
 *
 * @param argc Argument count.
 * @param argv Argument vector; argv[1] optionally names the configuration
 *             file, defaulting to "configuration.toml".
 * @return EXIT_SUCCESS on a completed render, EXIT_FAILURE if the configured
 *         output format is not supported.
 */
int main(int argc, char** argv) {
  const auto config_file = (argc == 2) ? argv[1] : "configuration.toml";
  const auto config{loadConfig(config_file)};

  // Create the scene to render
  auto world{create_world()};

  // Create a camera
  std::unique_ptr<Camera> camera =
      std::make_unique<PinholeCamera>(config.camera);

  // Set film (image) parameters
  UPtr<Film> image;
  auto file_format{config.image.file_format};
  std::println("Rendering scene and saving to {}", config.image.filename);
  if (file_format.compare("exr") == 0) {
    image = std::make_unique<EXRImage>(config.image, camera->image_width(),
                                       camera->image_height());
  } else if (file_format.compare("ppm") == 0) {
    image = std::make_unique<PPMImage>(config.image, camera->image_width(),
                                       camera->image_height());
  } else {
    std::cerr << "Error: Invalid file format! Please choose a supported format "
                 "in the configuration file."
              << std::endl;
    return EXIT_FAILURE;
  }

  // Render loop
  if (camera && image && world) render(*camera, *image, world.get());

  return EXIT_SUCCESS;
}
