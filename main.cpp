#include <iostream>
#include <string>

#include <functional>
#include <vector>
#include <map>

#include "logo.hpp"
#include "env.hpp"
#include "release.hpp"
#include "failsafe.hpp"
#include "version.hpp"

#include "usage.hpp"

static const std::string root_pw_warning = " warning, root password is not set";
static const std::string banner_file_missing = " access error, banner file: ";

static std::string logo_file;

int main(int argc, char *argv[]) {

	usage_t usage = {
		.args = { argc, argv },
		.info = {
			.name = "banner",
			.version = BANNER_VERSION,
			.author = "Oskari Rauta",
			.copyright = "2026, Oskari Rauta",
			.description = "\nbanner is program used to display a logo of Openwrt system after user logs in\n"
		},
		.options = {
			{ "logo", { .key = "l", .word = "logo", .desc = "use a named logo", .flag = usage_t::REQUIRED, .name = "name" }},
			{ "subtitle", { .key = "s", .word = "subtitle", .desc = "use a named subtitle", .flag = usage_t::REQUIRED, .name = "name" }},
			{ "classic", { .key = "c", .word = "classic", .desc = "use classic logo" }},
			{ "failsafe", { .key = "f", .word = "failsafe", .desc = "use failsafe banner" }},
			{ "file", { .word = "file", .desc = "read logo from file", .flag = usage_t::REQUIRED, .name = "filename" }},
			{ "variant", { .word = "variant", .desc = "show a system variation label", .flag = usage_t::REQUIRED, .name = "text" }},
			{ "list", { .word = "list", .desc = "list logo and subtext names" }},
			{ "version", { .key = "v", .word = "version", .desc = "show version" }},
			{ "help", { .key = "h", .word = "help", .desc = "this usage message" }}
		}
	};

	if ( usage["help"] ) {

		std::cout << usage << "\n" << usage.help() << "\n" << std::endl;
		return 0;

	} else if ( usage["version"] ) {

		std::cout << usage.version() << std::endl;
		return 0;

	} else if ( usage["list"] ) {

		std::cout << usage.version() << "\n" << std::endl;

		std::cout << "list of logos:\n";
		bool first = true;
		for ( const auto& name : banner::available_logos()) {
			if ( !first )
				std::cout << ", ";
			std::cout << name;
			first = false;
		}
		std::cout << "\n\nlist of subtitles:\n";
		first = true;
		for ( const auto& name : banner::available_subtitles()) {
			if ( !first )
				std::cout << ", ";
			std::cout << name;
			first = false;
		}
		std::cout << "\n\ndefault logo: modern"
			<< "\ndefault subtitle: none (unless no logo, subtitle or file defined, when default is italy)" << std::endl;

		return 0;
	}

	if ( !usage.validated ) {

		auto errors = usage.errors();

		std::cerr << "command-line errors found:\n" << errors << std::endl;
		std::cerr << "\naborting, fatal errors occurred while parsing command-line arguments." << std::endl;
		return 1;
	}

	if ( usage["failsafe"] ) {

		std::cout <<
			banner::failsafe_msg() <<
			std::endl;

		return 0;
	}

	BANNER props;

	if ( !usage["logo"] && !usage["subtitle"] && !usage["file"] ) {

		props.logo = default_logo;
		props.subtitle = SUBTITLE::ITALY;
	}

	if ( usage["logo"] ) {

		try {
			props.logo = parse_logo(usage["logo"].value);
		} catch ( const std::runtime_error &e ) {
			std::cerr << "error: " << e.what() << std::endl;
			return 1;
		}
	}

	if ( usage["classic"] ) {

		if ( usage["logo"] ) {
			std::cerr << "error: cannot combine --logo with --classic" << std::endl;
			return 1;
		}

		props.logo = LOGO::CLASSIC;
	}

	if ( usage["subtitle"] ) {

		try {
			props.subtitle = parse_subtitle(usage["subtitle"].value);
		} catch ( const std::runtime_error &e ) {
			std::cerr << "error: " << e.what() << std::endl;
			return 1;
		}
	}

	if ( usage["file"] )
		logo_file = usage["file"].value;

	if ( !logo_file.empty() && ( usage["logo"] || usage["subtitle"] || usage["classic"] )) {
		std::cerr << "error: --file cannot be combined with --logo, --subtitle or --classic" << std::endl;
		return 1;
	}

	std::string variant;
	if ( usage["variant"] ) {
		variant = usage["variant"].value;
		int width = banner::variant_width(variant);
		if ( width < 0 || width > 32 ) {
			std::cerr << "error: variant must be valid printable UTF-8 no wider than 32 columns" << std::endl;
			return 1;
		}
	}

	bool variant_inline = false;
	std::string logo(banner::logo(logo_file, props, variant, &variant_inline));
	std::string os_release, os_commit;

	banner::release_info(os_release, os_commit);
	std::string release_text = " OpenWrt";

	if ( !os_release.empty())
		release_text += " " + os_release;

	if ( !os_commit.empty())
		release_text += ", git commit " + os_commit;

	bool nopasswd = banner::root_password_is_empty();

	std::string warning_msg(banner::logo_error ? ( banner_file_missing + logo_file ) : "");
	bool nowarning = warning_msg.empty();

	// All widths are measured from the rendered strings (display columns),
	// never from hardcoded tables, so new logos/subtitles need no size data.
	int art_width = banner::longest_line_width(logo);
	int release_width = banner::longest_line_width(release_text);
	int warn_width = 0;
	if ( nopasswd )
		warn_width = std::max(warn_width, banner::longest_line_width(root_pw_warning));
	if ( !nowarning )
		warn_width = std::max(warn_width, banner::longest_line_width(warning_msg));

	int total = std::max(art_width, std::max(release_width, warn_width));
	if ( total < 1 )
		total = 1;

	std::string separator;
	std::string footer_separator;
	if (!variant.empty() && !variant_inline) {
		std::string badge = " ■ " + variant + " ■ ";
		int badge_width = banner::variant_width(variant) + 6;
		if ( total < badge_width + 1 )
			total = badge_width + 1;
		int dashes = total - 1 - badge_width;
		int left = dashes / 2;
		int right = dashes - left;
		separator = " " + std::string(left, '-') + badge + std::string(right, '-');
		footer_separator = " " + std::string(total - 1, '-');
	} else {
		separator = " " + std::string(total - 1, '-');
		footer_separator = separator;
	}

	std::cout <<
			logo << "\n" <<
			separator << "\n" <<
			release_text << "\n" <<
			( nopasswd ? ( root_pw_warning + "\n" ) : "" ) <<
			( nowarning ? "" : ( warning_msg + "\n" )) <<
			footer_separator << std::endl;

	return 0;
}
