#pragma once

#include <string_view>

namespace hulk {

[[nodiscard]] auto version() noexcept -> std::string_view;

} // namespace hulk
