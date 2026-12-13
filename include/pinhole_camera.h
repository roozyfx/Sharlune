#ifndef INCLUDE_PINHOLE_CAMERA_H_
#define INCLUDE_PINHOLE_CAMERA_H_
#include <cstddef>

#include "camera.h"
#include "common.h"
#include "configuration.h"
#include "vectormath.h"

/**
 * @file pinhole_camera.h
 * @brief A simple pinhole camera with anti-aliasing and recursive tracing.
 */

/**
 * @brief An ideal pinhole camera looking from one point towards another.
 *
 * The constructor derives the whole viewport from the look-from/look-at pair,
 * the up vector and the vertical field of view: an orthonormal camera frame
 * (u, v, w), the viewport extent, and the per-pixel step vectors used to walk
 * across it. Pixels are anti-aliased by jittered supersampling, and each
 * sample is traced recursively up to a bounce limit.
 */
class PinholeCamera : public Camera {
 public:
  /**
   * @brief Constructs a camera and derives its viewport geometry.
   *
   * The image height follows from @p image_width and @p aspect_ratio, and the
   * focal length from the distance between @p look_from and @p look_at.
   *
   * @param look_from Position of the camera in world space.
   * @param look_at Point the camera is aimed at.
   * @param v_up World up vector, used to orient the camera frame.
   * @param image_width Horizontal resolution in pixels.
   * @param aspect_ratio Width divided by height of the image.
   * @param vertical_fov Vertical field of view, in degrees.
   * @param sample_per_pixel Number of jittered samples averaged per pixel.
   * @param max_depth Maximum number of bounces traced per sample.
   */
  explicit PinholeCamera(const Point3& look_from, const Point3& look_at,
                         const Vec3& v_up, const size_t image_width = 800,
                         const Float aspect_ratio = Float(16) / Float(9),
                         const Float vertical_fov = 90.,
                         const size_t sample_per_pixel = 100,
                         const size_t max_depth = 50)
      : cam_center_(look_from),
        cam_look_at_(look_at),
        cam_v_up_(v_up),
        image_width_(image_width),
        aspect_ratio_(aspect_ratio),
        vertical_fov_(vertical_fov),
        sample_per_pixel_(sample_per_pixel),
        max_depth_(max_depth) {
    image_height_ = static_cast<size_t>(
        std::max(static_cast<Float>(image_width_) / aspect_ratio_, Float(1)));
    focal_length_ = length(cam_center_ - cam_look_at_);
    // Calculate the u,v,w unit basis vectors for the camera coordinate frame.
    w_ = normalize(cam_center_ - cam_look_at_);
    u_ = normalize(cross(cam_v_up_, w_));
    v_ = cross(w_, u_);

    viewport_height_ = vfov2viewport_height(vertical_fov_, focal_length_);
    viewport_width_ = viewport_height_ * (static_cast<Float>(image_width_) /
                                          static_cast<Float>(image_height_));

    viewport_u_ = viewport_width_ * u_;
    viewport_v_ = -viewport_height_ * v_;

    u_length_ = viewport_width_ / static_cast<Float>(image_width_);
    v_length_ = viewport_height_ / static_cast<Float>(image_height_);
    d_u_ = Vec3(u_length_, 0, 0);
    d_v_ = Vec3(0, -v_length_, 0);

    data_.reserve(image_height_);
  }

  /**
   * @brief Constructs a camera from parsed configuration.
   *
   * @param config Camera settings read from the configuration file.
   */
  explicit PinholeCamera(const CameraConfig& config)
      : PinholeCamera(config.look_from, config.look_at, config.v_up,
                      config.image_width, config.aspect_ratio,
                      config.vertical_fov, config.sample_per_pixel,
                      config.max_depth) {}

  ~PinholeCamera() override = default;

  /// @return Position of the camera in world space.
  inline constexpr Point3 center() const override { return cam_center_; }
  /// @return Horizontal resolution in pixels.
  inline constexpr size_t image_width() const override { return image_width_; }
  /// @return Vertical resolution in pixels, derived from the aspect ratio.
  inline constexpr size_t image_height() const override {
    return image_height_;
  }

  /// @return Reference to the accumulated image buffer.
  inline DataStorage& data() override { return data_; }

  /**
   * @brief Appends the three channels of a pixel to a row.
   *
   * @param color Colour of the pixel, consumed by the call.
   * @param[in,out] row Row to append the channels to.
   */
  // TODO Improve efficiency
  inline void write_pixel(Color&& color, DataRow& row) override {
    row.push_back(color.x);
    row.push_back(color.y);
    row.push_back(color.z);
  }

  /**
   * @brief Appends a finished row to the image buffer.
   *
   * @param row The row to append, consumed by the call.
   */
  inline void write_line(DataRow&& row) override { data_.push_back(row); }

  /**
   * @brief Averages several jittered samples to colour one pixel.
   *
   * Casts sample_per_pixel_ rays through random points inside the pixel's
   * footprint and returns their mean colour, which is what anti-aliases the
   * image.
   *
   * @param x Pixel column, counted from the left.
   * @param y Pixel row, counted from the top.
   * @param world The scene to trace rays against.
   * @return The averaged colour of pixel (@p x, @p y).
   */
  Color sample_pixel_color(const size_t x, const size_t y,
                           const RenderNodes* const world) const override;

 private:
  /**
   * @brief Centre of the top-left pixel of the viewport.
   *
   * @return World-space location of pixel (0, 0)'s centre.
   */
  constexpr const Point3 pixel00_center_loc() const {
    const Point3 viewport_top_left = cam_center_ - focal_length_ * w_ -
                                     viewport_u_ * 0.5 - viewport_v_ * 0.5;
    return viewport_top_left + d_u_ * 0.5 + d_v_ * 0.5;
  }

  /**
   * @brief Centre of an arbitrary pixel of the viewport.
   *
   * @param x Pixel column, counted from the left.
   * @param y Pixel row, counted from the top.
   * @return World-space location of that pixel's centre.
   */
  inline Point3 pixel_center_loc(const size_t x, const size_t y) const {
    return pixel00_center_loc() + static_cast<Float>(x) * d_u_ +
           static_cast<Float>(y) * d_v_;
  }

  /**
   * @brief Draws a random point inside a pixel's footprint.
   *
   * @param x Pixel column, counted from the left.
   * @param y Pixel row, counted from the top.
   * @return A world-space point jittered around that pixel's centre.
   */
  Point3 pixel_sample(const size_t x, const size_t y) const;

  /**
   * @brief Direction from the camera towards a point on the viewport.
   *
   * @param pixel_center The target point on the viewport.
   * @return The (unnormalized) ray direction.
   */
  inline Vec3 ray_direction(const Point3& pixel_center) const {
    return pixel_center - cam_center_;
  }

  /**
   * @brief Traces a ray and returns the colour it carries back.
   *
   * On a hit, the material scatters the ray and the colour of the scattered
   * ray is attenuated by the material's albedo, recursively. On a miss, the
   * ray gets the background gradient. Recursion stops at @p depth 0, returning
   * black, which is what keeps deeply nested bounces from running away.
   *
   * @param r The ray to trace.
   * @param world The scene to trace against.
   * @param depth Remaining bounce budget.
   * @return The colour seen along @p r.
   */
  Color ray_color(const Ray& r, const RenderNodes* const world,
                  size_t depth) const;

  /**
   * @brief Converts a vertical field of view to a viewport height.
   *
   * @param vfov Vertical field of view, in degrees.
   * @param focal_length Distance from the camera to the viewport.
   * @return Height of the viewport in world units.
   */
  Float vfov2viewport_height(const Float vfov, const Float focal_length) const {
    // Convert to Radians
    auto theta{Float(0.0174533) * vfov};
    auto h{std::tan(Float(theta) / 2)};
    return 2 * h * focal_length;
  }

  Point3 cam_center_ = Point3(0., 0., 0.);    ///< Camera position (look-from).
  Point3 cam_look_at_ = Point3(0., 0., -1.);  ///< Point the camera aims at.
  Vec3 cam_v_up_ = Vec3(0., 1., 0.);          ///< World up vector.

  size_t image_width_{800};  ///< Horizontal resolution in pixels.
  Float aspect_ratio_{Float(16) / Float(9)};  ///< Image width over height.
  /// Vertical resolution, derived from the width and the aspect ratio.
  size_t image_height_ = static_cast<size_t>(
      std::max(static_cast<Float>(image_width_) / aspect_ratio_, Float(1)));

  Float focal_length_{1.};   ///< Distance from the camera to the viewport.
  Float vertical_fov_{90.};  ///< Vertical field of view, in degrees.
  /// Height of the viewport in world units.
  Float viewport_height_{vfov2viewport_height(vertical_fov_, focal_length_)};
  /// Width of the viewport in world units.
  Float viewport_width_ = viewport_height_ * static_cast<Float>(image_width_) /
                          static_cast<Float>(image_height_);
  Vec3 viewport_u_{Vec3(viewport_width_, 0, 0)};    ///< Viewport left-to-right.
  Vec3 viewport_v_{Vec3(0, -viewport_height_, 0)};  ///< Viewport top-to-bottom.

  Float u_length_{viewport_width_ / image_width_};    ///< Pixel width.
  Float v_length_{viewport_height_ / image_height_};  ///< Pixel height.
  Vec3 d_u_{Vec3(u_length_, 0, 0)};   ///< Step from one pixel to the next.
  Vec3 d_v_{Vec3(0, -v_length_, 0)};  ///< Step from one row to the next.
  Vec3 u_, v_, w_;  ///< Orthonormal camera frame: right, up, backwards.

  size_t sample_per_pixel_{10};  ///< Jittered samples averaged per pixel.
  size_t max_depth_{7};  ///< Maximum number of bounces traced per sample.
  DataStorage data_{};   ///< Accumulated image buffer.
};

#endif  // INCLUDE_PINHOLE_CAMERA_H_
