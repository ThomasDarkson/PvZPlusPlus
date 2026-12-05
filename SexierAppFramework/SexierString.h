#pragma once
#include <string>
#ifdef _USE_WIDE_STRING
using SexierString = std::wstring;
#else
using SexierString = std::string;
#endif
