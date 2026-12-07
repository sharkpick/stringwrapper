#include <stringwrapper.hpp>

namespace stringwrapper
{

std::string trim_space(const std::string& s) noexcept
{
    static constexpr std::string_view whitespace_chars = " \r\n\t\v\f";
    const auto start = s.find_first_not_of(whitespace_chars);
    return start == std::string::npos
        ? ""
        : s.substr(start, s.find_last_not_of(whitespace_chars) - start + 1);
}

inline void try_append_vector(std::vector<std::string>& vector, std::string s, bool trimFields, bool removeEmptyFields) noexcept
{
    if (trimFields) { s = trim_space(s); }
    if (!removeEmptyFields || !s.empty()) { vector.push_back(s); }
}

std::vector<std::string> split(const std::string& s, std::string_view delimiter, bool trimFields, bool removeEmptyFields) noexcept
{
    std::vector<std::string> results{};
    size_t previous{},
        position{};
    while ((position = s.find(delimiter, previous)) != std::string::npos)
    {
        try_append_vector(results, s.substr(previous, position - previous), trimFields, removeEmptyFields);
        previous = position + delimiter.size();
    }
    if (previous < s.size())
    {
        try_append_vector(results, s.substr(previous), trimFields, removeEmptyFields);
    }
    return results;
}

} // end namespace stringwrapper