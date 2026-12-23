#pragma once

using u32char           =char32_t;
using u16char           =char16_t;
using os_char           =char;

#define to_oschar       to_u8
// os_char 为非 Windows 平台的窄字符；C++20 起 u8"" 是 char8_t，不能直接作为 OSString(char) 的字符类型。
#define OS_TEXT(str)    str
#define U8_TEXT(str)    u8##str
#define U16_TEXT(str)   u##str
#define U32_TEXT(str)   U##str

#define os_string       std::string
#define os_regex        std::regex

#define os_main         main
#define os_out          std::cout
#define os_in           std::cin
#define os_err          std::cerr
#define os_log          std::clog
