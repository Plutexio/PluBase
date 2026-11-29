//
// Created by Plutex on 11/29/26.
//
// fmt formatter for PluSTL strings, so they can be passed to the log macros directly:
//   PLU_INFO("Loaded {0}", name);        // no name.CStr()
// Accepts the same format specs as any other fmt string ("{:>20}", "{:?}", ...).
//

#ifndef PLUBASE_STRINGFORMAT_H
#define PLUBASE_STRINGFORMAT_H

#include "PluSTL/String/String.h"
#include <spdlog/fmt/fmt.h>

// An spdlog built on std::format does not bring fmt in.
#ifndef SPDLOG_USE_STD_FORMAT

// BasicString has begin()/end(), so fmt/ranges.h (also pulled in by fmt/xchar.h) would format it as
// a list of characters and clash with the formatter below. Opt out through fmt's own trait, declared
// here because including ranges.h would land it in every translation unit.
FMT_BEGIN_NAMESPACE
template<typename T, typename Char>
struct is_range;

template<typename CharT, typename Allocator, typename Char>
struct is_range<Plu::BasicString<CharT, Allocator>, Char>
{
	static constexpr bool value = false;
};
FMT_END_NAMESPACE

template<typename CharT, typename Allocator>
struct fmt::formatter<Plu::BasicString<CharT, Allocator>, CharT> : fmt::formatter<fmt::basic_string_view<CharT>, CharT>
{
	template<typename FormatContext>
	auto format(const Plu::BasicString<CharT, Allocator>& str, FormatContext& ctx) const
	{
		return fmt::formatter<fmt::basic_string_view<CharT>, CharT>::format({str.CStr(), str.Length()}, ctx);
	}
};

#endif

#endif //PLUBASE_STRINGFORMAT_H
