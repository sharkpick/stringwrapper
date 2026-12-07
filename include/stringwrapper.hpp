#pragma once

#include <string>
#include <vector>

namespace stringwrapper
{

std::string trim_space(const std::string& s) noexcept;
std::vector<std::string> split(const std::string& s, std::string_view delimiter, bool trimFields=false, bool removeEmptyFields=false) noexcept;

} // end namespace stringwrapper