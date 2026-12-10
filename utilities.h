#pragma once

#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

namespace utilities
{

inline std::string stringList(const std::vector<std::string>& strings)
{
    std::ostringstream ss;
    for (const std::string& s : strings) { ss << s << ", "; }
    const std::string str = ss.str();
    return str.empty() ? "" : str.substr(0, str.size() - 2);
}

inline bool in(const std::string& string, const std::vector<std::string>& vector)
{
    return std::find(vector.cbegin(), vector.cend(), string) != vector.cend();
}

}

# define OPTION_CASE(name, names, func) \
    if (in(name, names)) { func continue; }

