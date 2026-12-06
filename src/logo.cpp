#include <fstream>
#include <sstream>
#include <streambuf>
#include <filesystem>
#include <algorithm>
#include <exception>
#include <vector>
#include <map>

#include "common.hpp"
#include "logo.hpp"

#include <iostream>

bool banner::logo_error = false;

static std::map<std::string, LOGO> logo_names = {
	{ "NONE", LOGO::NO_LOGO }, { "NO_LOGO", LOGO::NO_LOGO },
	{ "CLASSIC", LOGO::CLASSIC },
	{ "CLASSIC2", LOGO::CLASSIC2 },
	{ "MODERN", LOGO::MODERN },
	{ "TINY", LOGO::TINY },
	{ "SMALL", LOGO::SMALL },
	{ "THIN", LOGO::THIN },
	{ "SIMPLE", LOGO::SIMPLE },
	{ "ROUND", LOGO::ROUND },
	{ "GRAFFITI", LOGO::GRAFFITI },
	{ "SPORT", LOGO::SPORT },
	{ "PAINT", LOGO::PAINT },
	{ "BLOCKY", LOGO::BLOCKY }, { "DEFAULT", LOGO::MODERN }
};

static std::map<std::string, SUBTITLE> subtitle_names = {
	{ "NONE", SUBTITLE::NO_SUBTITLE }, { "NO_SUBTEXT", SUBTITLE::NO_SUBTITLE }, { "NO_SUBTITLE", SUBTITLE::NO_SUBTITLE },
	{ "DEFAULT", SUBTITLE::NO_SUBTITLE },
	{ "PLAIN", SUBTITLE::PLAIN },
	{ "EXTENDED", SUBTITLE::EXTENDED },
	{ "THINTEXT", SUBTITLE::THINTEXT },
	{ "ITALY", SUBTITLE::ITALY },
	{ "ITALY_WIDE", SUBTITLE::ITALY_WIDE },
	{ "BOLD", SUBTITLE::BOLD },
	{ "LARGE", SUBTITLE::LARGE }
};

static std::map<LOGO, std::string> logos = {

	{ LOGO::NO_LOGO, "" },

	{ LOGO::CLASSIC,
		" _______                     ________        __   \n"
		"|       |.-----.-----.-----.|  |  |  |.----.|  |_ \n"
		"|   -   ||  _  |  -__|     ||  |  |  ||   _||   _|\n"
		"|_______||   __|_____|__|__||________||__|  |____|\n"
		"         |__| W I R E L E S S   F R E E D O M     \n"
	},

	{ LOGO::CLASSIC2,
		"  ░░░░░░  ░░░░░░░ ░░░░░░░ ░░░   ░░ ░░░  ░░░░░░░░░░  ░░░░░░░░░\n"
		" ░▒█████░ ░██▓███░░▓█████░███▄  ██░██░ ░░░█▓▒█████▄░▒█████▓▒░\n"
		"░▒██▒  ██▒▒██▒ ▀██▒▓█▒░░▀ ██▀█░ ██▒▓█░░█▒░█▓▒▓█▒ ▀██░ ▒██▒░░░\n"
		"░▒██░ ░██▒▒██░  █▓▒████░  ██░▀█ ██▒░█▒░█▒░█▒░▓█░ ▄█▀  ▒██▒░  \n"
		"░░██░ ░██░▒██▄▄█▓░▒▓█▒░░▄ ██▒ █▌██▒░█▒▒██░█▒▒██▀██▄   ░█▓▒░  \n"
		" ░▒████▓▒░▒██▒░░░░▒██████▒██░ ▀███░ ░██▒██░░░██ ░▒██░ ░██▒░  \n"
		"  ░░░▒▒░░ ░▓█▒░   ░░░░░▒░░▒░░  ░░▒░ ░░░░▒░  ░░▒  ░▒░░ ░░▒░░  \n"
		"                           W I R E L E S S    F R E E D O M  \n"
	},

	{ LOGO::MODERN,
		" ░░░░░░ ░░░░ ░░░░░░ ░░░ ░░ ░░░░ ░░░ ░░░░ ░░░░░░░░\n"
		"░░▒▓█▒░░▓███▄░█████░██░░██░██░░ ░██░▓███▄▓████▓▒░\n"
		"░█▓░░▓█░▓█░██░██▒░░ ██▓░██░██░░ ░██░▓█░██░░██▒░░░\n"
		"░█▓░░▓█░▓█▄█▀░████░ ██▒▓██░██░▓▒░██░▓█▄█▀ ░██▒░\n"
		"░█▓░░▓█░▓█▒░ ░██▒░░ ██░▒██░██░▓▓░██░▓█▀█▓ ░██▒░\n"
		"░░▒▓█▒░░▓█▒░ ░█████░██░ ██░░██▓▒▓█░░▓█░█▓ ░██▒░\n"
		" ░░░░░░ ░░░░ ░░░░░░ ░░░ ░░ ░░ ░░░░ ░░░ ░░ ░░░░░\n"
	},

	{ LOGO::TINY,
		"╔═╗──────╔╦═╦╗─╔╗ \n"
		"║║╠═╦═╦═╦╣║║║╠╦╣╚╗\n"
		"║║║╬║╩╣║║║║║║║╔╣╔╣\n"
		"╚═╣╔╩═╩╩═╩═╩═╩╝╚═╝\n"
		"──╚╝              \n"
	},

	{ LOGO::SMALL,
		"▒█▀▀▀█ █▀▀█ █▀▀ █▀▀▄ ▒█░░▒█ █▀▀█ ▀▀█▀▀\n"
		"▒█░░▒█ █░░█ █▀▀ █░░█ ▒█▒█▒█ █▄▄▀ ░░█░░\n"
		"▒█▄▄▄█ █▀▀▀ ▀▀▀ ▀░░▀ ▒█▄▀▄█ ▀░▀▀ ░░▀░░\n"
	},

	{ LOGO::THIN,
		"░▒█▀▀▀█░▄▀▀▄░█▀▀░█▀▀▄░▒█░░▒█░█▀▀▄░▀█▀\n"
		"░▒█░░▒█░█▄▄█░█▀▀░█░▒█░▒█▒█▒█░█▄▄▀░░█░\n"
		"░▒█▄▄▄█░█░░░░▀▀▀░▀░░▀░▒▀▄▀▄▀░▀░▀▀░░▀░\n"
	},

	{ LOGO::SIMPLE,
		" _______                       ________        __   \n"
		"|       |.-----..-----..-----.|  |  |  |.----.|  |_ \n"
		"|   -   ||  _  ||  -__||     ||  |  |  ||   _||   _|\n"
		"|_______||   __||_____||__|__||________||__|  |____|\n"
		"         |__|                                       \n"
	},

	{ LOGO::ROUND,
		" .--.                   .-.   .-.      .-. \n"
		": ,. :                  : :.-.: :     .' `.\n"
		": :: :.---.  .--. ,-.,-.: :: :: :.--. `. .'\n"
		": :; :: .; `' '_.': ,. :: `' `' ;: ..' : : \n"
		"`.__.': ._.'`.__.':_;:_; `.,`.,' :_;   :_; \n"
		"      : :                                  \n"
		"      :_;                                  \n"
	},

	{ LOGO::GRAFFITI,
		"       ▄▄▄·▄▄▄ . ▐ ▄ ▄▄▌ ▐ ▄▌▄▄▄  ▄▄▄▄▄\n"
		" ▄█▀▄ ▐█ ▄█▀▄.▀·•█▌▐███· █▌▐█▀▄ █·•██  \n"
		"▐█▌.▐▌ ██▀·▐▀▀▪▄▐█▐▐▌██▪▐█▐▐▌▐▀▀▄  ▐█.▪\n"
		"▐█▌.▐▌▐█▪·•▐█▄▄▌██▐█▌▐█▌██▐█▌▐█•█▌ ▐█▌·\n"
		" ▀█▄▀▪.▀    ▀▀▀ ▀▀ █▪ ▀▀▀▀ ▀▪.▀  ▀ ▀▀▀ \n"
	},

	{ LOGO::SPORT,
		"░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░\n"
		"░░░░░     ░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░   ░░░░░░░░   ░░░░░░░░░░░   ░░░░\n"
		"▒▒▒   ▒▒▒▒   ▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒▒   ▒▒▒▒▒▒▒▒   ▒▒▒▒▒▒▒▒▒▒▒   ▒▒▒▒\n"
		"▒   ▒▒▒▒▒▒▒▒   ▒  ▒   ▒▒▒▒▒▒   ▒▒▒▒▒   ▒   ▒▒▒   ▒▒▒  ▒▒▒   ▒  ▒    ▒       ▒▒\n"
		"▓   ▓▓▓▓▓▓▓▓   ▓  ▓▓   ▓▓▓  ▓▓▓   ▓▓▓   ▓▓   ▓   ▓▓   ▓▓▓   ▓▓   ▓▓▓▓▓▓   ▓▓██\n"
		"▓   ▓▓▓▓▓▓▓▓   ▓  ▓▓▓   ▓         ▓▓▓   ▓▓   ▓   ▓  ▓   ▓   ▓▓   ▓▓▓▓▓▓   ▓▓██\n"
		"▓▓▓   ▓▓▓▓▓   ▓▓   ▓   ▓▓  ▓▓▓▓▓▓▓▓▓▓   ▓▓   ▓  ▓  ▓▓▓▓     ▓▓   ▓▓▓▓▓▓   ▓███\n"
		"█████     ██████   ████████     ████    ██   █   ████████   █    ███████   ███\n"
		"████████████████   ███████████████████████████████████████████████████████████\n"
		"▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀\n"
	},

	{ LOGO::PAINT,
		" ▄█████▄ ██████▄ ██████ ██    ██ ██     ██ ██████▄ █████████\n"
		" ██  ▀██ ██  ▀██ ██     ██▄   ██ ██     ██ ██  ▀██ ▀▀▀███▀▀▀\n"
		" ██   ██ ██   ██ ██     ████  ██ ██▄   ▄██ ██   ██    ███   \n"
		" ██   ██ ██  ▄██ █████  ███   ██ ███ ▄ ███ ██  ▄█▀    ███   \n"
		" ▒▒   ▒▒ ▒▒▒▒▒▒░ ▒▒▒▒▒  ▒▒ ▒▒ ▒▒ ▒▒▒ ▒ ▒▒▒ ▒▒▒▒▒▒     ▒▒▒   \n"
		" ▒▒   ▒▒ ▒▒      ▒▒     ▒▒ ▒▒ ▒▒ ░▒▒░▒░▒▒░ ▒▒  ▒▒░    ▒▒▒   \n"
		" ▒▒░  ▒▒ ▒▒      ▒▒     ▒▒  ▒▒▒▒  ▒▒▒▒▒▒▒  ▒▒   ▒▒    ▒▒▒   \n"
		"  ░░░░░  ░░      ░░░░░░ ░░   ░░░   ░ ░ ░   ░░   ░░    ░░░   \n"
	},

	{ LOGO::BLOCKY,
		"  ░░░░░░░░  ░░░░░░░░░  ░░░░░░░░░ ░░░░   ░░░░░ ░░░░░░   ░░░░░░ ░░░░░░░░░░  ░░░░░░░░░░\n"
		" ░░▒████▒░░ ░▒█████▒░░ ░▒█████▒░ ░▒██   ▒██▒░ ░▒██▒░   ░▒██▒░ ░▒██████▒░░ ░▒██████▒░\n"
		" ░▒█░  ░█▒░ ░▒█▒░ ▒█▒░ ░▒██▒░    ░▒██▄  ▒██▒░ ░▒██▒░   ░▒██▒░ ░▒█▒░  ▒█▒░ ░░░▒██▒░░░\n"
		" ░▒█░  ░█▒░ ░▒█▒░ ▒█▒░ ░▒█████▒░ ░▒████▄▒██▒░ ░▒██▒░▒█▒░▒██▒░ ░▒█▒░  ▒█▒░   ░▒██▒░  \n"
		" ░▒█░  ░█▒░ ░▒█████▒░░ ░▒██▒░    ░▒██▒▀████▒░ ░▒███▒███▒███▒░ ░▒██████▒░    ░▒██▒░  \n"
		" ░░▒████▒░░ ░▒██▒░░░░  ░▒█████▒░ ░▒██▒  ███▒░ ░░▒████▒████▒░░ ░▒██▒░▒██▒░   ░▒██▒░  \n"
		"  ░░░░░░░░  ░░░░░░░    ░░░░░░░░░ ░░░░░  ░░░░░  ░░░░░░ ░░░░░░  ░░░░░░░░░░░   ░░░░░░  \n"
	}
};

static std::map<SUBTITLE, std::string> subtitles = {

	{ SUBTITLE::NO_SUBTITLE, "" },
	{ SUBTITLE::PLAIN, "Wireless freedom " },
	{ SUBTITLE::EXTENDED, "W I R E L E S S   F R E E D O M " },
	{ SUBTITLE::THINTEXT, "𝖶 𝗂𝗋𝖾𝗅𝖾𝗌𝗌 𝖿𝗋𝖾𝖾𝖽𝗈𝗆 " },
	{ SUBTITLE::ITALY, "𝙒 𝙞𝙧𝙚𝙡𝙚𝙨𝙨 𝙛𝙧𝙚𝙚𝙙𝙤𝙢 " },
	{ SUBTITLE::ITALY_WIDE, "𝙒  𝙞 𝙧 𝙚 𝙡 𝙚 𝙨 𝙨   𝙛 𝙧 𝙚 𝙚 𝙙 𝙤 𝙢 "},
	{ SUBTITLE::BOLD, "𝗪 𝗶𝗿𝗲𝗹𝗲𝘀𝘀 𝗳𝗿𝗲𝗲𝗱𝗼𝗺 " },
	{ SUBTITLE::LARGE,
		"▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n"
		"██░███░██▄██░▄▄▀█░▄▄█░██░▄▄█░▄▄█░▄▄████░▄▄▄█░▄▄▀█░▄▄█░▄▄█░▄▀█▀▄▄▀█░▄▀▄░█\n"
		"██░█░█░██░▄█░▀▀▄█░▄▄█░██░▄▄█▄▄▀█▄▄▀████░▄▄██░▀▀▄█░▄▄█░▄▄█░█░█░██░█░█▄█░█\n"
		"██▄▀▄▀▄█▄▄▄█▄█▄▄█▄▄▄█▄▄█▄▄▄█▄▄▄█▄▄▄████░████▄█▄▄█▄▄▄█▄▄▄█▄▄███▄▄██▄███▄█\n"
		"▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀\n"
	}
};

// One display-width metric for everything. Logo/subtitle sizes and per-logo
// offsets used to live in separate tables here; they are now derived by
// measuring the strings below, so adding a logo or subtitle means editing
// only the art/name maps (plus the inline denylist for multi-line
// subtitles that cannot share a row with the variant label).
static std::string rtrim_spaces(const std::string& s) {

	size_t end = s.size();
	while ( end > 0 && ( s[end - 1] == ' ' || s[end - 1] == '\t' ))
		end--;

	return s.substr(0, end);
}

static bool is_single_line(const std::string& s) {

	return s.find('\n') == std::string::npos;
}

// Primary display names in enum order. Aliases (NO_LOGO, NO_SUBTEXT,
// DEFAULT, ...) keep working in parse_* but are not listed, so adding a
// logo or subtitle means appending one line here and one art entry above.
static const std::vector<std::pair<LOGO, const char*>> logo_display_names = {
	{ LOGO::NO_LOGO, "none" },
	{ LOGO::CLASSIC, "classic" },
	{ LOGO::CLASSIC2, "classic2" },
	{ LOGO::MODERN, "modern" },
	{ LOGO::TINY, "tiny" },
	{ LOGO::SMALL, "small" },
	{ LOGO::THIN, "thin" },
	{ LOGO::SIMPLE, "simple" },
	{ LOGO::ROUND, "round" },
	{ LOGO::GRAFFITI, "graffiti" },
	{ LOGO::SPORT, "sport" },
	{ LOGO::PAINT, "paint" },
	{ LOGO::BLOCKY, "blocky" },
};

static const std::vector<std::pair<SUBTITLE, const char*>> subtitle_display_names = {
	{ SUBTITLE::NO_SUBTITLE, "none" },
	{ SUBTITLE::PLAIN, "plain" },
	{ SUBTITLE::EXTENDED, "extended" },
	{ SUBTITLE::THINTEXT, "thintext" },
	{ SUBTITLE::ITALY, "italy" },
	{ SUBTITLE::ITALY_WIDE, "italy_wide" },
	{ SUBTITLE::BOLD, "bold" },
	{ SUBTITLE::LARGE, "large" },
};

const std::vector<std::string> banner::available_logos(void) {

	std::vector<std::string> out;
	for ( const auto& p : logo_display_names )
		out.emplace_back(p.second);
	return out;
}

const std::vector<std::string> banner::available_subtitles(void) {

	std::vector<std::string> out;
	for ( const auto& p : subtitle_display_names )
		out.emplace_back(p.second);
	return out;
}

LOGO parse_logo(const std::string& name) {

	std::string _name = common::to_upper(name);

	if ( auto it = std::find_if(logo_names.begin(), logo_names.end(), [_name](const std::pair<std::string, LOGO>& p) { return p.first == _name; });
		it != logo_names.end())
		return it -> second;

	throw std::runtime_error("invalid logo name " + name + ", try using argument -list to see available logo names");
}

SUBTITLE parse_subtitle(const std::string& name) {

	std::string _name = common::to_upper(name);

	if ( auto it = std::find_if(subtitle_names.begin(), subtitle_names.end(), [_name](const std::pair<std::string, SUBTITLE>& p) { return p.first == _name; });
		it != subtitle_names.end())
		return it -> second;

	throw std::runtime_error("invalid subtitle name " + name + ", try using argument -list to see available subtitle names");
}

static bool decode_utf8(const std::string& s, size_t& pos, unsigned int& cp) {
	if (pos >= s.size())
		return false;

	unsigned char c = static_cast<unsigned char>(s[pos++]);
	if (c < 0x80) {
		cp = c;
		return true;
	}

	unsigned int min_value;
	size_t extra;
	if ((c & 0xE0) == 0xC0) {
		cp = c & 0x1F; extra = 1; min_value = 0x80;
	} else if ((c & 0xF0) == 0xE0) {
		cp = c & 0x0F; extra = 2; min_value = 0x800;
	} else if ((c & 0xF8) == 0xF0) {
		cp = c & 0x07; extra = 3; min_value = 0x10000;
	} else {
		return false;
	}

	if (pos + extra > s.size())
		return false;
	for (size_t i = 0; i < extra; i++) {
		unsigned char next = static_cast<unsigned char>(s[pos++]);
		if ((next & 0xC0) != 0x80)
			return false;
		cp = (cp << 6) | (next & 0x3F);
	}

	return cp >= min_value && cp <= 0x10FFFF && !(cp >= 0xD800 && cp <= 0xDFFF);
}

static int codepoint_width(unsigned int cp) {
	if (cp == 0x200D || cp == 0x034F || cp == 0x061C || cp == 0xFEFF ||
	    (cp >= 0x0300 && cp <= 0x036F) ||
	    (cp >= 0x1AB0 && cp <= 0x1AFF) || (cp >= 0x1DC0 && cp <= 0x1DFF) ||
	    (cp >= 0x200B && cp <= 0x200F) || (cp >= 0x2028 && cp <= 0x2029) ||
	    (cp >= 0x20D0 && cp <= 0x20FF) || (cp >= 0x2060 && cp <= 0x206F) ||
	    (cp >= 0xFE00 && cp <= 0xFE0F) ||
	    (cp >= 0xFE20 && cp <= 0xFE2F) || (cp >= 0xE0100 && cp <= 0xE01EF))
		return 0;
	if (cp >= 0x1100 && (cp <= 0x115F || cp == 0x2329 || cp == 0x232A ||
	    (cp >= 0x2E80 && cp <= 0xA4CF && cp != 0x303F) ||
	    (cp >= 0xAC00 && cp <= 0xD7A3) || (cp >= 0xF900 && cp <= 0xFAFF) ||
	    (cp >= 0xFE10 && cp <= 0xFE19) || (cp >= 0xFE30 && cp <= 0xFE6F) ||
	    (cp >= 0xFF00 && cp <= 0xFF60) || (cp >= 0xFFE0 && cp <= 0xFFE6) ||
	    (cp >= 0x1F300 && cp <= 0x1FAFF) || (cp >= 0x20000 && cp <= 0x3FFFD)))
		return 2;
	return 1;
}

const int banner::variant_width(const std::string& text) {
	if (text.empty())
		return -1;

	int width = 0;
	size_t pos = 0;
	while (pos < text.size()) {
		unsigned int cp;
		if (!decode_utf8(text, pos, cp) || cp < 0x20 || (cp >= 0x7F && cp <= 0x9F))
			return -1;
		width += codepoint_width(cp);
	}
	return width > 0 ? width : -1;
}

const int banner::longest_line_width(const std::string& text) {
	int width = 0;
	std::stringstream ss(text);
	std::string line;
	while (std::getline(ss, line, '\n')) {
		int current = 0;
		size_t pos = 0;
		while (pos < line.size()) {
			unsigned int cp;
			if (!decode_utf8(line, pos, cp))
				return -1;
			current += codepoint_width(cp);
		}
		width = std::max(width, current);
	}
	return width;
}

const std::string banner::logo(const std::string& filename, const BANNER& props,
		const std::string& variant, bool* variant_inline) {
	if (variant_inline)
		*variant_inline = false;

	if ( props.logo == LOGO::NO_LOGO && props.subtitle == SUBTITLE::NO_SUBTITLE )
		return "";

	banner::logo_error = false;
	std::string s(logos[props.logo]);
	if ( props.subtitle != SUBTITLE::NO_SUBTITLE ) {

		std::string raw = subtitles[props.subtitle];
		bool inline_ok = banner::subtitle_allows_inline(props.subtitle) && filename.empty();
		std::string sub_block;

		// Single-line subtitles always end at the same column, with or
		// without the variant badge: two columns before the art's measured
		// edge. This reproduces the historical look (the old per-logo offset
		// plus the conventional trailing space in the subtitle strings) as
		// one uniform rule, and keeps the text inside the separator corners
		// instead of flush with them.
		static const int right_inset = 2;

		if ( is_single_line(raw)) {

			std::string text = rtrim_spaces(raw);
			bool embedded = false;

			if ( !variant.empty() && inline_ok ) {

				std::string badge = "■ " + variant + " ■";
				int art_width = longest_line_width(s);
				int badge_width = longest_line_width(badge);
				int text_width = longest_line_width(text);
				int target = art_width - right_inset;
				int pad = target - 1 - badge_width - text_width;

				if ( art_width > 0 && badge_width >= 0 && text_width >= 0 && pad >= 1 ) {
					sub_block = " " + badge + std::string(pad, ' ') + text;
					embedded = true;
					if ( variant_inline )
						*variant_inline = true;
				}
			}

			if ( !embedded ) {

				int art_width = longest_line_width(s);
				int text_width = longest_line_width(text);
				int pad = art_width - right_inset - text_width;

				if ( art_width > 0 && text_width >= 0 && pad >= 0 )
					sub_block = std::string(pad, ' ') + text;
				else
					sub_block = text;
			}
		} else {

			// Multiline subtitles keep their own shape, exactly as before.
			sub_block = raw;
		}

		s += sub_block.empty() ? "" : sub_block;
	}

	if ( !filename.empty() && std::filesystem::exists(filename)) {

		if ( std::ifstream ifs(filename); ifs) {

			s = std::string((std::istreambuf_iterator<char>(ifs)),
					(std::istreambuf_iterator<char>()));

			if ( !s.empty() && s.back() == '\n' )
				s.erase(std::prev(s.end()));

		} else banner::logo_error = true;

	} else if ( !filename.empty()) banner::logo_error = true;

	if ( !s.empty()) {

		std::vector<std::string> lines;
		std::stringstream ss(s);
		std::string line;

		while ( std::getline(ss, line, '\n'))
			lines.push_back(line);

		if ( !lines.empty() && lines.back() == "" )
			lines.pop_back();

		s = "";
		for ( std::string l : lines )
			s += " " + l + "\n";

		s.pop_back();
	}

	return "\n" + s;
}

const bool banner::subtitle_allows_inline(const SUBTITLE& subtitle) {

	auto it = subtitles.find(subtitle);
	if ( it == subtitles.end())
		return false;

	return is_single_line(it -> second);
}


