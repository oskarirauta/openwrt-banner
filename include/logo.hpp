#pragma once
#include <string>
#include <vector>

enum LOGO {
	NO_LOGO, CLASSIC, CLASSIC2, MODERN, TINY, SMALL, THIN, SIMPLE, ROUND, GRAFFITI, SPORT, PAINT, BLOCKY
};

enum SUBTITLE {
	NO_SUBTITLE, PLAIN, EXTENDED, THINTEXT, ITALY, ITALY_WIDE, BOLD, LARGE
};

static const LOGO default_logo = LOGO::MODERN;
static const SUBTITLE default_subtitle = SUBTITLE::NO_SUBTITLE;

struct BANNER {

	public:

		LOGO logo = default_logo;
		SUBTITLE subtitle = default_subtitle;
};

LOGO parse_logo(const std::string& name);
SUBTITLE parse_subtitle(const std::string& name);

namespace banner {

	extern bool logo_error;

	const std::string logo(const std::string& filename = "", const BANNER& props = BANNER(),
		const std::string& variant = "", bool* variant_inline = nullptr);
	const int variant_width(const std::string& text);
	const int longest_line_width(const std::string& text);
	const bool subtitle_allows_inline(const SUBTITLE& subtitle);
	const std::vector<std::string> available_logos(void);
	const std::vector<std::string> available_subtitles(void);
}
