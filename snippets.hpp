
#pragma once 

#include <type_traits>
#include <algorithm>
#include <utility>
#include <limits>
#include <cmath>
#include <cstdint>
#include <array>

namespace snippets 
{

template<typename S> 
constexpr inline uint32_t rgba32(S r, S g, S b, S a) noexcept
{
    return ((static_cast<uint32_t>(r) << 24) 
            | (static_cast<uint32_t>(g) << 16)
            | (static_cast<uint32_t>(b) << 8)
            | (static_cast<uint32_t>(a));
}

template<typename S>
constexpr inline uint32_t rgb32(S r, S g, S b) noexcept
{
    return rgba32(r, g, b, static_cast<S>(0xFF));
}

template<typename S>
constexpr inline S red32(uint32_t rgba) noexcept
{
    return ((static_cast<int32_t>(rgba) & 0xFF000000) >> 24);
}

template<typename S>
constexpr inline S green32(uint32_t rgba) noexcept 
{
    return ((static_cast<uint32_t>(rgba) & 0x00FF0000) >> 16);
}

template<typename S> 
constexpr inline S blue32(uint32_t rgba) noexcept 
{
    return ((static_cast<uint32_t>(rgba) & 0x0000FF00) >> 8);
}

#if __cplusplus > 202002L
#include <concepts>

/*!
 * \con AnyOf
 * \brief Is T the one of the types specified in U?
 */
template<typename T, typename... U>
concept AnyOf = (std::same_as<T, U> || ...);

#    define SNIPPETS_CONSTEVAL consteval

#else 
#    define SNIPPETS_CONSTEVAL constexpr
#endif

/*!
 * \brief Decays pointers and references to their underlying types.
 */
template<typename T>
struct decay_all
{
    using type = std::remove_pointer_t<std::decay_t<T>>;
};

template<typename T>
using decay_all_t = typename decay_all<T>::type;

/*!
 * \brief Are two decayed types the same?
 * \tparam T Pointer, reference, or other
 */
template<typename T, typename U>
constexpr bool is_decay_all_equ = std::is_same_v<decay_all<T>, decay_all<U>>;

template<typename _Iter, typename _Pred, typename _Counter>
_Iter find_nth(_Iter begin, _Iter end, _Pred closure, _Counter nth)
{
    return std::find_if(begin, end, [&](const auto& v) {
        return closure(v) && !(--nth);
    });
}

/*!
 * \brief Equivalent to std::unreachable() from C++23
 */
inline void unreachable [[noreturn]] ()
{
#if __cplusplus >= 202302L
    std::unreachable()
#else
#   if defined(__GNUC__)
    __builtin_unreachable();
#   elif defined(_MSC_VER)
    __assume(false);
#   else
    assert(false);
#   endif
#endif
}

/*!
 * \brief Compare two floating point numbers for equality
 * \param a Number 1
 * \param b Number 2
 * \tparam T Floating point type such as float or double
 * \return a==b
 */
#if __cplusplus >= 202002L
template<std::floating_point T>
#else 
template<typename T>
#endif
bool float_equals(T a, T b) noexcept
{
    if (a == b) // inf and nan
    {
        return true;
    }
    constexpr auto eps = std::numeric_limits<T>::epsilon();
    constexpr auto min = std::numeric_limits<T>::min();
    const auto absA = std::abs(a);
    const auto absB = std::abs(b);
    const auto diff = std::abs(a - b);
    if (a == 0 || b == 0 || diff < min)
    {
        return diff < (eps * min);
    }
    else
    {
        return diff / (absA + absB) < eps;
    }
}

/*!
 * \brief Rescale an input
 * \param px Value to rescale
 * \param end_min Minimum of output scale
 * \param end_max Maximum of output scale
 * \param start_min Minimum of input scale
 * \param start_max Maxinum of input scale
 * \return Scaled to
 */
template<typename T>
constexpr inline T rescale(T px, T end_min, T end_max, T start_min, T start_max)
{
    return end_min + ((px - start_min) / (start_max - start_min)) * (end_max - end_min);
}

/*!
 * \brief Compute a lookup table at compile time
 */
template<auto start_min, auto start_max, auto end_min, auto end_max>
SNIPPETS_CONSTEVAL auto compute_conversion_table()
{
    std::array<uint32_t, (size_t)(start_max - start_min + 1)> table;
    for (int i = 0; i < table.size(); ++i)
    {
        auto v = static_cast<uint32_t>(rescale<decltype(start_min)>(i, end_min, end_max, start_min, start_max));
        table[i] = rgb32(v, v, v);
    }
    return table;
}

}
