#ifndef INCLUDE_EXR_IMAGE_H_
#define INCLUDE_EXR_IMAGE_H_

#include <cstddef>
#include <fstream>
#include <string_view>

#include "common.h"
#include "configuration.h"
#include "film.h"

/**
 * @file exr_image.h
 * @brief An extremely simple EXR Image class.
 */

/**
 * @brief A @ref Film writing OpenEXR files through OpenEXR's RgbaOutputFile.
 *
 * Unlike @ref PPMImage nothing is written before write() is called: the file is
 * created there and closed again straight away.
 */
class EXRImage : public Film {
  std::string filename_;  ///< Path of the file to write.
  size_t width_;          ///< Image width in pixels.
  size_t height_;         ///< Image height in pixels.
  int max_val_;           ///< Value a normalized channel of 1.0 corresponds to.
  std::ofstream file_;    ///< Unused; EXR writing goes through OpenEXR.
  // TODO
  size_t num_channels_{3};  ///< Colour channels stored per pixel.

 public:
  /**
   * @brief Records the parameters of the image to be written.
   *
   * @param filename Path of the file to write.
   * @param width Image width in pixels.
   * @param height Image height in pixels.
   * @param max_val Value a normalized channel of 1.0 corresponds to.
   * @param num_channels Colour channels stored per pixel.
   */
  explicit EXRImage(std::string_view filename, const size_t width,
                    const size_t height, const int max_val,
                    const size_t num_channels = 3);

  /**
   * @brief Records the parameters using settings from the configuration.
   *
   * @param config Image settings read from the configuration file.
   * @param width Image width in pixels.
   * @param height Image height in pixels.
   */
  explicit EXRImage(const ImageConfig& config, const size_t width,
                    const size_t height)
      : EXRImage(config.filename, width, height, config.max_val,
                 config.num_channels) {}

  ~EXRImage() override = default;

  EXRImage(const EXRImage&) = delete;
  EXRImage(EXRImage&&) = default;

  /**
   * @brief Writes the pixel data as an OpenEXR file.
   *
   * Flattens the rows into a half-float RGBA buffer with an opaque alpha and
   * hands it to OpenEXR. Write errors are reported on stderr rather than
   * propagated.
   *
   * @param data The image, one row of interleaved channel values per entry.
   */
  void write(const DataStorage& data) override;

  /// @return Image width in pixels.
  constexpr inline size_t width() const { return width_; }
  /// @return Image height in pixels.
  constexpr inline size_t height() const { return height_; }
  /// @return Value a normalized channel of 1.0 corresponds to.
  constexpr inline int max_val() const final { return max_val_; }
  /// @return Colour channels stored per pixel.
  constexpr inline size_t num_channels() const final { return num_channels_; }
};

#endif  // INCLUDE_EXR_IMAGE_H_
