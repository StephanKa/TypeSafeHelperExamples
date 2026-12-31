#include <myproject/version.hpp>

namespace myproject {
std::string_view version_string() noexcept { return Version::String; }
}// namespace myproject
