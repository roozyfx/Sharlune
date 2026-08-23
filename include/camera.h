#ifndef INCLDUE_CAMERA_H_
#define INCLDUE_CAMERA_H_
#include <cmath>

#include "common.h"
#include "render_nodes.h"
#include "vectormath.h"

/**
 * @file camera.h
 * @brief Interface every camera model implements.
 */

/**
 * @brief Camera Interface.
 *
 * A camera owns the image plane: it knows the resolution, it turns a pixel
 * coordinate into a colour by tracing rays into the scene, and it accumulates
 * the result into a buffer the @ref Film can write out.
 *
 * @see PinholeCamera
 */
class Camera {
 public:
  virtual ~Camera() = default;

  /**
   * @brief Position of the camera in world space.
   *
   * @return The eye point rays are cast from.
   */
  virtual constexpr Point3 center() const = 0;

  /**
   * @brief Horizontal resolution of the rendered image.
   *
   * @return Image width in pixels.
   */
  virtual constexpr size_t image_width() const = 0;

  /**
   * @brief Vertical resolution of the rendered image.
   *
   * @return Image height in pixels.
   */
  virtual constexpr size_t image_height() const = 0;

  /**
   * @brief The accumulated image buffer.
   *
   * @return Reference to the rows written so far.
   */
  virtual DataStorage& data() = 0;

  /**
   * @brief Appends one pixel to a row of the image.
   *
   * @param color Colour of the pixel, consumed by the call.
   * @param[in,out] row Row to append the pixel's channels to.
   */
  virtual void write_pixel(Color&& color, DataRow& row) = 0;

  /**
   * @brief Appends a finished row to the image buffer.
   *
   * @param row The row to append, consumed by the call.
   */
  virtual void write_line(DataRow&& row) = 0;

  /**
   * @brief Computes the colour of one pixel.
   *
   * @param x Pixel column, counted from the left.
   * @param y Pixel row, counted from the top.
   * @param world The scene to trace rays against.
   * @return The colour of pixel (@p x, @p y).
   */
  virtual Color sample_pixel_color(const size_t x, const size_t y,
                                   const RenderNodes* const world) const = 0;

 protected:
  /**
   * @brief Applies gamma correction to a colour, in place.
   *
   * Approximates a gamma of 2 by taking the square root of each channel, to
   * move a linear-space colour into gamma space.
   *
   * @param[in,out] color The colour to correct.
   */
  inline void linear_to_gamma(Color&& color) const {
    color.x = std::sqrt(color.x);
    color.y = std::sqrt(color.y);
    color.z = std::sqrt(color.z);
  }
};

#endif  // INCLDUE_CAMERA_H_
