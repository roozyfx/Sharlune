#ifndef INCLUDE_FILEM_H_
#define INCLUDE_FILEM_H_
#include <cstddef>

#include "common.h"

/**
 * @file film.h
 * @brief Interface for the surface a rendered image is written to.
 */

/**
 * @brief Abstract output target for a rendered image.
 *
 * Implementations decide the file format and the encoding of pixel values;
 * see @ref EXRImage and @ref PPMImage.
 */
class Film {
 public:
  virtual ~Film() = default;

  /**
   * @brief Number of colour channels stored per pixel.
   *
   * @return The channel count, e.g. 3 for RGB.
   */
  virtual constexpr size_t num_channels() const = 0;

  /**
   * @brief Value a normalized channel of 1.0 maps to on output.
   *
   * @return The maximum encodable channel value.
   */
  virtual constexpr int max_val() const = 0;

  /**
   * @brief Writes a full image to the output.
   *
   * @param data The image, one row of interleaved channel values per entry.
   */
  virtual void write(const DataStorage& data) = 0;
};

#endif  // INCLUDE_FILEM_H_
