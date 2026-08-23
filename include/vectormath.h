#ifndef INCLUDE_VECTOR_MATH_H_
#define INCLUDE_VECTOR_MATH_H_

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include "common.h"

/**
 * @file vectormath.h
 * @brief The tuple algebra behind points, vectors and colours.
 *
 * A single @ref Tuple template, parameterized on its dimension, a tag type and
 * a pack of CRTP *skills*, generates every geometric type the renderer uses.
 * The tag keeps types with the same shape distinct — a Point3 is not a Vec3 —
 * and the skills decide which operations each type actually supports. Cross
 * products, for instance, are only granted to @ref Vec3, so an expression that
 * asks for the cross product of two colours fails to compile.
 *
 * Every skill is a class template taking its own deriving type, and injects
 * its operators as hidden friends, so they are found by argument-dependent
 * lookup and never participate in unrelated overload resolution.
 */

/**
 * @brief Storage for an N-dimensional tuple.
 *
 * Only the 2, 3 and 4-dimensional specializations exist; the primary template
 * is left undefined so that any other dimension is a compile error.
 *
 * @tparam N Number of components.
 */
template <size_t N>
struct TupleData;

/// Storage for a 2-dimensional tuple.
template <>
struct TupleData<2> {
  Float x{}, y{};  ///< The components, in order.

  /**
   * @brief Read access to a component by compile-time index.
   *
   * @tparam I Index of the component, which must be less than 2.
   * @return Const reference to the requested component.
   */
  template <size_t I>
  constexpr const Float& get() const noexcept {
    static_assert(I < 2, "index out of range");
    if constexpr (I == 0)
      return x;
    else
      return y;
  }

  /**
   * @brief Write access to a component by compile-time index.
   *
   * @tparam I Index of the component, which must be less than 2.
   * @return Reference to the requested component.
   */
  template <size_t I>
  constexpr Float& get() noexcept {
    static_assert(I < 2, "index out of range");
    if constexpr (I == 0)
      return x;
    else
      return y;
  }
};

/// Storage for a 3-dimensional tuple.
template <>
struct TupleData<3> {
  Float x{}, y{}, z{};  ///< The components, in order.

  /**
   * @brief Read access to a component by compile-time index.
   *
   * @tparam I Index of the component, which must be less than 3.
   * @return Const reference to the requested component.
   */
  template <size_t I>
  constexpr const Float& get() const noexcept {
    static_assert(I < 3, "index out of range");
    if constexpr (I == 0)
      return x;
    else if constexpr (I == 1)
      return y;
    else
      return z;
  }

  /**
   * @brief Write access to a component by compile-time index.
   *
   * @tparam I Index of the component, which must be less than 3.
   * @return Reference to the requested component.
   */
  template <size_t I>
  constexpr Float& get() noexcept {
    static_assert(I < 3, "index out of range");
    if constexpr (I == 0)
      return x;
    else if constexpr (I == 1)
      return y;
    else
      return z;
  }
};

/// Storage for a 4-dimensional tuple.
template <>
struct TupleData<4> {
  Float x{}, y{}, z{}, w{};  ///< The components, in order.

  /**
   * @brief Read access to a component by compile-time index.
   *
   * @tparam I Index of the component, which must be less than 4.
   * @return Const reference to the requested component.
   */
  template <size_t I>
  constexpr const Float& get() const noexcept {
    static_assert(I < 4, "index out of range");
    if constexpr (I == 0)
      return x;
    else if constexpr (I == 1)
      return y;
    else if constexpr (I == 2)
      return z;
    else
      return w;
  }

  /**
   * @brief Write access to a component by compile-time index.
   *
   * @tparam I Index of the component, which must be less than 4.
   * @return Reference to the requested component.
   */
  template <size_t I>
  constexpr Float& get() noexcept {
    static_assert(I < 4, "index out of range");
    if constexpr (I == 0)
      return x;
    else if constexpr (I == 1)
      return y;
    else if constexpr (I == 2)
      return z;
    else
      return w;
  }
};

/**
 * @brief An N-dimensional tuple carrying exactly the skills it is given.
 *
 * CRTP: each skill in @p Skills is instantiated with this very type and
 * contributes its operators to it, so the set of operations a tuple supports
 * is chosen at the point where the alias is declared.
 *
 * @tparam N Number of components; must be 2, 3 or 4.
 * @tparam Tag Empty type distinguishing otherwise identical tuples, so that
 *         points, vectors and colours never convert into one another.
 * @tparam Skills CRTP skill templates granting operations to this tuple.
 *
 * @see Vec3, Point3, Color
 */
template <size_t N, typename Tag, template <typename> class... Skills>
  requires(N > 1 and N < 5)
class Tuple : public TupleData<N>, public Skills<Tuple<N, Tag, Skills...>>... {
 public:
  static constexpr size_t Dim = N;  ///< Number of components.

  /// Constructs a tuple with all components zero-initialized.
  Tuple() = default;

  /**
   * @brief Constructs a tuple from exactly N component values.
   *
   * @tparam Args Types of the components, each convertible to @ref Float.
   * @param args The component values, in order.
   */
  template <typename... Args>
    requires(sizeof...(Args) == N and
             (std::is_convertible_v<Args, Float> and ...))
  explicit Tuple(Args... args) : TupleData<N>(static_cast<Float>(args)...) {}

  Tuple(const Tuple&) = default;
  Tuple& operator=(const Tuple&) = default;
  Tuple(Tuple&&) = default;
  Tuple& operator=(Tuple&&) = default;
  ~Tuple() = default;

  /**
   * @brief Number of components of this tuple.
   *
   * @return The dimension N.
   */
  static constexpr size_t dimension() noexcept { return N; }
};

/* CRTP Skills */

/**
 * @brief Grants component-wise addition of two tuples of the same type.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class Addable {
  /**
   * @brief Adds a tuple into another, component-wise.
   *
   * @param[in,out] lhs Tuple added into.
   * @param rhs Tuple to add.
   * @return Reference to @p lhs.
   */
  friend Derived& operator+=(Derived& lhs, const Derived& rhs) {
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((lhs.template get<I>() += rhs.template get<I>()), ...);
    }(std::make_index_sequence<Derived::Dim>{});

    return lhs;
  }

  /**
   * @brief Adds two tuples, component-wise.
   *
   * @param lhs Left operand, taken by value and used as the result.
   * @param rhs Right operand.
   * @return The component-wise sum.
   */
  friend Derived operator+(Derived lhs, const Derived& rhs) {
    lhs += rhs;
    return lhs;
  }
};

/**
 * @brief Grants component-wise subtraction of two tuples of the same type.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class Subtractable {
  /**
   * @brief Subtracts a tuple from another, component-wise.
   *
   * @param[in,out] lhs Tuple subtracted from.
   * @param rhs Tuple to subtract.
   * @return Reference to @p lhs.
   */
  friend Derived& operator-=(Derived& lhs, const Derived& rhs) {
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((lhs.template get<I>() -= rhs.template get<I>()), ...);
    }(std::make_index_sequence<Derived::Dim>{});

    return lhs;
  }

  /**
   * @brief Subtracts two tuples, component-wise.
   *
   * @param lhs Left operand, taken by value and used as the result.
   * @param rhs Right operand.
   * @return The component-wise difference.
   */
  friend Derived operator-(Derived lhs, const Derived& rhs) {
    lhs -= rhs;
    return lhs;
  }
};

/**
 * @brief Grants unary negation.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class Negatable {
  /**
   * @brief Negates every component.
   *
   * @param val Tuple to negate, taken by value and used as the result.
   * @return The component-wise negation.
   */
  friend Derived operator-(Derived val) {
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((val.template get<I>() = -val.template get<I>()), ...);
    }(std::make_index_sequence<Derived::Dim>{});

    return val;
  }
};

/**
 * @brief Grants scaling by a scalar.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class Multipliable {
  /**
   * @brief Scales a tuple in place.
   *
   * @param[in,out] lhs Tuple to scale.
   * @param k Scalar factor.
   * @return Reference to @p lhs.
   */
  friend Derived& operator*=(Derived& lhs, const Float k) {
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((lhs.template get<I>() *= k), ...);
    }(std::make_index_sequence<Derived::Dim>{});

    return lhs;
  }

  /**
   * @brief Scales a tuple by a scalar on the right.
   *
   * @param lhs Tuple to scale, taken by value and used as the result.
   * @param k Scalar factor.
   * @return The scaled tuple.
   */
  friend Derived operator*(Derived lhs, const Float k) {
    lhs *= k;
    return lhs;
  }

  /**
   * @brief Scales a tuple by a scalar on the left.
   *
   * @param k Scalar factor.
   * @param lhs Tuple to scale.
   * @return The scaled tuple.
   */
  friend Derived operator*(const Float k, const Derived& lhs) {
    return lhs * k;
  }
};

/**
 * @brief Grants division by a scalar.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class Dividable {
  /**
   * @brief Divides a tuple in place.
   *
   * @param[in,out] lhs Tuple to divide.
   * @param k Scalar divisor.
   * @return Reference to @p lhs.
   */
  friend Derived& operator/=(Derived& lhs, const Float k) {
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((lhs.template get<I>() /= k), ...);
    }(std::make_index_sequence<Derived::Dim>{});

    return lhs;
  }

  /**
   * @brief Divides a tuple by a scalar.
   *
   * @param lhs Tuple to divide, taken by value and used as the result.
   * @param k Scalar divisor.
   * @return The divided tuple.
   */
  friend Derived operator/(Derived lhs, const Float k) {
    lhs /= k;
    return lhs;
  }
};

/**
 * @brief Grants Euclidean length, normalization and a near-zero test.
 *
 * Requires the @ref DotProductable and @ref Dividable skills.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class HasL2Distance {
  /**
   * @brief Squared Euclidean length, avoiding the square root.
   *
   * @param d The tuple to measure.
   * @return The dot product of @p d with itself.
   */
  friend Float length_squared(const Derived& d) { return dot(d, d); }

  /**
   * @brief Euclidean length.
   *
   * @param d The tuple to measure.
   * @return The L2 norm of @p d.
   */
  friend Float length(const Derived& d) { return std::sqrt(length_squared(d)); }

  /**
   * @brief Scales a tuple to unit length.
   *
   * @param v The tuple to normalize.
   * @return A tuple with the same direction and length 1.
   * @throw std::runtime_error if @p v is too short to normalize reliably.
   */
  friend Derived normalize(const Derived& v) {
    const Float length_v{length(v)};
    if (length_v < std::numeric_limits<Float>::epsilon())
      throw std::runtime_error("input vector has a length very close to 0.");
    return v / length_v;
  }

  /**
   * @brief Tests whether every component is negligibly small.
   *
   * @param v The tuple to test.
   * @return true if all components are smaller than @ref VERY_SMALL in
   *         magnitude.
   */
  friend bool near_zero(const Derived& v) {
    return [&]<size_t... I>(std::index_sequence<I...>) {
      return ((std::abs(v.template get<I>()) < VERY_SMALL) and ...);
    }(std::make_index_sequence<Derived::Dim>{});
  }
};

/**
 * @brief Element-wise product (mainly for colors).
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class HadamardProductable {
  /**
   * @brief Multiplies two tuples component by component.
   *
   * @param c1 First operand.
   * @param c2 Second operand.
   * @param max_val Scale each product is divided by, keeping the result in the
   *        same range as the operands.
   * @return The component-wise product, scaled by @p max_val.
   */
  // TODO Remove max_val and move it out of here
  friend Derived hadamard_product(const Derived& c1, const Derived& c2,
                                  const size_t max_val = 255) {
    Derived c3;
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((c3.template get<I>() = c1.template get<I>() * c2.template get<I>() /
                               static_cast<Float>(max_val)),
       ...);
    }(std::make_index_sequence<Derived::Dim>{});
    return c3;
  }
};

/**
 * @brief Grants streaming of the components, separated by single spaces.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class Printable {
  /**
   * @brief Writes the components to a stream, space-separated.
   *
   * @param[in,out] o Stream to write to.
   * @param d Tuple to write.
   * @return Reference to @p o.
   */
  friend std::ostream& operator<<(std::ostream& o, const Derived& d) {
    // up until (including) one before last element, so we have the space
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((o << d.template get<I>() << " "), ...);
    }(std::make_index_sequence<Derived::Dim - 1>{});
    // for the last element to prevent space at the end
    o << d.template get<Derived::Dim - 1>();
    return o;
  }
};

/**
 * @brief Grants the dot product.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
class DotProductable {
  /**
   * @brief Dot product of two tuples.
   *
   * @param u First operand.
   * @param v Second operand.
   * @return The sum of the component-wise products.
   */
  friend Float dot(const Derived& u, const Derived& v) {
    return [&]<size_t... I>(std::index_sequence<I...>) {
      return ((u.template get<I>() * v.template get<I>()) + ...);
    }(std::make_index_sequence<Derived::Dim>{});
  }
};

/**
 * @brief Grants the cross product, which only 3-dimensional tuples may have.
 *
 * @tparam Derived The tuple type gaining the skill; must be 3-dimensional.
 */
template <typename Derived>
class CrossProductable {
  /**
   * @brief Cross product of two 3-dimensional tuples.
   *
   * @param u First operand.
   * @param v Second operand.
   * @return A tuple orthogonal to both @p u and @p v.
   */
  friend Derived cross(const Derived& u, const Derived& v) {
    static_assert(Derived::Dim == 3,
                  "Cross product is only defined for 3D vectors.");
    return Derived(u.y * v.z - u.z * v.y, -u.x * v.z + u.z * v.x,
                   u.x * v.y - u.y * v.x);
  }
};

/**
 * @brief Grants reflection about a normal and refraction through a surface.
 *
 * Requires the @ref DotProductable skill.
 *
 * @tparam Derived The tuple type gaining the skill.
 */
template <typename Derived>
// TODO name better!
class ReflectRefractable {
  /**
   * @brief Mirrors a vector about a surface normal.
   *
   * @param v Incident vector.
   * @param normal Unit surface normal.
   * @return The reflected vector.
   */
  friend Derived reflect(const Derived& v, const Derived& normal) {
    static_assert(
        requires(const Derived& vec) { dot(vec, vec); },
        "ReflectRefractable requires the DotProductable skill");
    return v - 2 * dot(v, normal) * normal;
  }

  /**
   * @brief Bends a vector across a surface according to Snell's law.
   *
   * The result is built from a component perpendicular to the normal and one
   * parallel to it. The caller is responsible for detecting total internal
   * reflection; this function assumes refraction is possible.
   *
   * @param uv Incident unit vector.
   * @param n Unit surface normal, facing the incident vector.
   * @param etai_over_etat Ratio of the refractive indices, incident over
   *        transmitted.
   * @return The refracted vector.
   */
  friend Derived refract(const Derived& uv, const Derived& n,
                         Float etai_over_etat) {
    auto cos_theta = std::min(dot(-uv, n), Float(1));
    Derived r_out_perp = etai_over_etat * (uv + cos_theta * n);
    Derived r_out_parallel =
        -std::sqrt(std::abs(Float(1.0) - length_squared(r_out_perp))) * n;
    return r_out_perp + r_out_parallel;
  }
};

/**
 * @brief Trait to safely extract the dimension of a Tuple even if incomplete.
 *
 * @tparam T The tuple type to inspect.
 */
template <typename T>
struct DimensionOf;

/// Extracts the dimension of a @ref Tuple.
template <size_t N, typename Tag, template <typename> class... Skills>
struct DimensionOf<Tuple<N, Tag, Skills...>> {
  static constexpr size_t value = N;  ///< The tuple's dimension.
};

/**
 * @brief Grants displacement of a point by a vector.
 *
 * The mixed point/vector affine algebra: adding a vector to a point moves it,
 * while the operand types stay distinct. The vector type is deduced rather
 * than named, and only has to match in dimension.
 *
 * @tparam Derived The point type gaining the skill.
 */
template <typename Derived>
class Translateable {
  /**
   * @brief Displaces a point by a vector, in place.
   *
   * @tparam Vec The vector type, of the same dimension as @p Derived.
   * @param[in,out] p Point to displace.
   * @param v Displacement.
   * @return Reference to @p p.
   */
  template <typename Vec>
  // Using DimensionOf and similarly for the next operators, to solve
  // "incomplete type '‘Tuple...::Skill>’' used in nested name specifier" error
  // (with gcc)
    requires(DimensionOf<Derived>::value == DimensionOf<Vec>::value and
             !std::is_same_v<Derived, Vec>)
  friend Derived& operator+=(Derived& p, const Vec& v) {
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((p.template get<I>() += v.template get<I>()), ...);
    }(std::make_index_sequence<Derived::Dim>{});
    return p;
  }

  /**
   * @brief Displaces a point by a vector.
   *
   * @tparam Vec The vector type, of the same dimension as @p Derived.
   * @param p Point to displace, taken by value and used as the result.
   * @param v Displacement.
   * @return The displaced point.
   */
  template <typename Vec>
    requires(DimensionOf<Derived>::value == DimensionOf<Vec>::value and
             !std::is_same_v<Derived, Vec>)
  friend Derived operator+(Derived p, const Vec& v) {
    p += v;
    return p;
  }

  /**
   * @brief Displaces a point by a vector, written the other way round.
   *
   * @tparam Vec The vector type, of the same dimension as @p Derived.
   * @param v Displacement.
   * @param p Point to displace, taken by value and used as the result.
   * @return The displaced point.
   */
  template <typename Vec>
    requires(DimensionOf<Derived>::value == DimensionOf<Vec>::value and
             !std::is_same_v<Derived, Vec>)
  friend Derived operator+(const Vec& v, Derived p) {
    p += v;
    return p;
  }

  /**
   * @brief Displaces a point by the opposite of a vector, in place.
   *
   * @tparam Vec The vector type, of the same dimension as @p Derived.
   * @param[in,out] p Point to displace.
   * @param v Displacement to subtract.
   * @return Reference to @p p.
   */
  template <typename Vec>
    requires(DimensionOf<Derived>::value == DimensionOf<Vec>::value and
             !std::is_same_v<Derived, Vec>)
  friend Derived& operator-=(Derived& p, const Vec& v) {
    [&]<size_t... I>(std::index_sequence<I...>) {
      ((p.template get<I>() -= v.template get<I>()), ...);
    }(std::make_index_sequence<Derived::Dim>{});

    return p;
  }

  /**
   * @brief Displaces a point by the opposite of a vector.
   *
   * @tparam Vec The vector type, of the same dimension as @p Derived.
   * @param p Point to displace, taken by value and used as the result.
   * @param v Displacement to subtract.
   * @return The displaced point.
   */
  template <typename Vec>
    requires(DimensionOf<Derived>::value == DimensionOf<Vec>::value and
             !std::is_same_v<Derived, Vec>)
  friend Derived operator-(Derived p, const Vec& v) {
    p -= v;
    return p;
  }
};

/**
 * @brief Grants subtraction of two points, yielding a vector between them.
 *
 * Parameterized on the vector type to produce, so the skill is applied as
 * `PointDifferenceable<Vec3>::Skill`.
 *
 * @tparam VectorType The vector type the difference of two points produces.
 */
template <typename VectorType>
struct PointDifferenceable {
  /**
   * @brief The skill itself, applied to a point type.
   *
   * @tparam Derived The point type gaining the skill.
   */
  template <typename Derived>
  class Skill {
    /**
     * @brief Subtracts two points.
     *
     * @param lhs Point subtracted from.
     * @param rhs Point to subtract.
     * @return The vector pointing from @p rhs to @p lhs.
     */
    friend VectorType operator-(const Derived& lhs, const Derived& rhs) {
      return [&]<size_t... I>(std::index_sequence<I...>) {
        return VectorType((lhs.template get<I>() - rhs.template get<I>())...);
      }(std::make_index_sequence<Derived::Dim>{});
    }
  };
};

/// A 2-dimensional vector: a direction and magnitude in the plane.
using Vec2 = Tuple<2, struct VectorTag, Addable, Subtractable, Multipliable,
                   Dividable, Negatable, Printable, HasL2Distance,
                   DotProductable, ReflectRefractable>;
/// A 3-dimensional vector, the only tuple granted the cross product.
using Vec3 = Tuple<3, struct VectorTag, Addable, Subtractable, Multipliable,
                   Dividable, Negatable, Printable, HasL2Distance,
                   DotProductable, CrossProductable, ReflectRefractable>;
/// A 4-dimensional vector, for homogeneous coordinates.
using Vec4 = Tuple<4, struct VectorTag, Addable, Subtractable, Multipliable,
                   Dividable, Negatable, Printable, HasL2Distance,
                   DotProductable, ReflectRefractable>;

/// A location in the plane; displaced by a @ref Vec2, differenced into one.
using Point2 = Tuple<2, struct PointTag, Negatable, Printable, Translateable,
                     PointDifferenceable<Vec2>::Skill>;
/// A location in space; displaced by a @ref Vec3, differenced into one.
using Point3 = Tuple<3, struct PointTag, Negatable, Printable, Translateable,
                     PointDifferenceable<Vec3>::Skill>;
/// A location in homogeneous space; displaced by a @ref Vec4.
using Point4 = Tuple<4, struct PointTag, Negatable, Printable, Translateable,
                     PointDifferenceable<Vec4>::Skill>;

/// An RGB colour, multiplied component-wise rather than dotted or crossed.
using Color = Tuple<3, struct ColorTag, Printable, Addable, Multipliable,
                    Dividable, HadamardProductable>;
/// An RGBA colour.
using Color4 = Tuple<4, struct ColorTag, Printable, Addable, Multipliable,
                     Dividable, HadamardProductable>;

#endif  // INCLUDE_VECTOR_MATH_H_
