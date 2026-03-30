#ifndef UTILS_H
#define UTILS_H
#include <ranges>

template <typename Container, typename T>
concept range_of_t =
    std::ranges::range<Container> &&
    std::convertible_to<std::ranges::range_reference_t<Container>, T>;

#endif //UTILS_H