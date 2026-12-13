#ifndef INCLUDE_CONFIGURATION_H_
#define INCLUDE_CONFIGURATION_H_
// Don't want exceptions with Toml++
#define TOML_EXCEPTIONS 0
#include <string_view>
#include <toml++/toml.hpp>

#include "vectormath.h"
/**
 * @file configuration.h
 * @brief Render settings read from the TOML configuration file.
 */

/// Camera specific settings.
struct CameraConfig {
  Point3 look_from;         ///< Position of the camera in world space.
  Point3 look_at;           ///< Point the camera is aimed at.
  Vec3 v_up;                ///< World up vector, orienting the camera frame.
  size_t image_width;       ///< Horizontal resolution in pixels.
  size_t image_height;      ///< Vertical resolution in pixels.
  Float aspect_ratio;       ///< Image width divided by height.
  size_t sample_per_pixel;  ///< Jittered samples averaged per pixel.
  size_t max_depth;         ///< Maximum number of bounces traced per sample.
  Float focal_length;       ///< Distance from the camera to the viewport.
  Float vertical_fov;       ///< Vertical field of view, in degrees.
};

/// Image settings.
struct ImageConfig {
  std::string filename;     ///< Output file name, extension included.
  std::string file_format;  ///< Output format, either "exr" or "ppm".
  int max_val;              ///< Value a normalized channel of 1.0 maps to.
  size_t num_channels;      ///< Colour channels stored per pixel.
};

/// Aggregate Configuration.
struct Configuration {
  CameraConfig camera;  ///< Camera settings.
  ImageConfig image;    ///< Output image settings.
};

/**
 * @brief Reads the render settings from a TOML file.
 *
 * Every setting falls back to a default when it is missing or malformed, and
 * the output format is appended to the file name as its extension. Parsing is
 * exception-free: a file that cannot be parsed is reported on stderr and
 * yields a default-constructed Configuration.
 *
 * @param filepath Path to the TOML configuration file.
 * @return The parsed configuration, or a default-constructed one on failure.
 */
Configuration loadConfig(std::string_view filepath);

#endif  // INCLUDE_CONFIGURATION_H_
