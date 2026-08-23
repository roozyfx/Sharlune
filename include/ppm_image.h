#ifndef INCLUDE_PPM_H_
#define INCLUDE_PPM_H_

#include <cstddef>
#include <fstream>
#include <string_view>

#include "common.h"
#include "configuration.h"
#include "film.h"

/**
 * @file ppm_image.h
 * @brief An extremely simple PPM Image class.
 */

/**
 * @brief A @ref Film writing plain-text PPM (P3) files.
 *
 * The header is written as soon as the object is constructed, and the pixel
 * data follows when write() is called.
 */
class PPMImage : public Film {
  std::string filename_;    ///< Path of the file being written.
  size_t width_;            ///< Image width in pixels.
  size_t height_;           ///< Image height in pixels.
  int max_val_;             ///< Value a normalized channel of 1.0 is scaled to.
  std::ofstream file_;      ///< Output stream, opened by the constructor.
  size_t num_channels_{3};  ///< Colour channels stored per pixel.

 public:
  /**
   * @brief Opens the file and writes the PPM header.
   *
   * @param filename Path of the file to write.
   * @param width Image width in pixels.
   * @param height Image height in pixels.
   * @param max_val Value a normalized channel of 1.0 is scaled to.
   * @param num_channels Colour channels stored per pixel.
   */
  explicit PPMImage(std::string_view filename, const size_t width,
                    const size_t height, const int max_val,
                    const size_t num_channels = 3);

  /**
   * @brief Opens the file using settings from the configuration.
   *
   * @param config Image settings read from the configuration file.
   * @param width Image width in pixels.
   * @param height Image height in pixels.
   */
  explicit PPMImage(const ImageConfig& config, const size_t width,
                    const size_t height)
      : PPMImage(config.filename, width, height, config.max_val,
                 config.num_channels) {}

  ~PPMImage() override = default;

  PPMImage(const PPMImage&) = delete;
  PPMImage(PPMImage&&) = default;

  /**
   * @brief Writes the pixel data to the already-opened file.
   *
   * Channel values are scaled by max_val() and written as integers, one pixel
   * per line.
   *
   * @param data The image, one row of interleaved channel values per entry.
   */
  void write(const DataStorage& data) override;

  /// @return Image width in pixels.
  constexpr inline size_t width() const { return width_; }
  /// @return Image height in pixels.
  constexpr inline size_t height() const { return height_; }
  /// @return Value a normalized channel of 1.0 is scaled to.
  constexpr inline int max_val() const final { return max_val_; }
  /// @return Colour channels stored per pixel.
  constexpr inline size_t num_channels() const final { return num_channels_; }
};

#endif  // INCLUDE_PPM_H_
