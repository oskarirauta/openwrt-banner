[![License:MIT](https://img.shields.io/badge/License-MIT-blue?style=plastic)](LICENSE)
[![C++ CI build](../../actions/workflows/build.yml/badge.svg)](../../actions/workflows/build.yml)

### openwrt-banner

Simple login banner / motd written in C++ - a replacement for the shell banner
used in a profile script. It draws an OpenWrt logo, the release information, and
warns when root has no password set.

The logo can be picked from several built-in styles or read from a file, and a
release name can be hardcoded at build time for branding. UTF-8 logo files are
supported. `--file` cannot be combined with `--logo`, `--subtitle` or
`--classic`, and `--logo` cannot be combined with `--classic`.

## <sub>Usage</sub>

```
./banner [options]

  -l, --logo <name>      use a named logo
  -s, --subtitle <name>  use a named subtitle
  -c, --classic          use the classic logo
  -f, --failsafe         show the failsafe banner
      --file <filename>  read the logo from a file (UTF-8)
      --variant <text>   show an optional system-variation label
      --list             list the available logo and subtitle names
  -v, --version          show version
  -h, --help             this usage message
```

Built-in logos: `none, classic, classic2, modern, tiny, small, thin, simple,
round, graffiti, sport, paint, blocky` (default: `modern`).

Subtitles: `none, plain, extended, thintext, italy, italy_wide, bold, large`.

With none of `--logo`, `--subtitle` or `--file` given, the default banner is the
`modern` logo with the `italy` subtitle.

`--variant <text>` optionally adds a short printable UTF-8 label (maximum 32 terminal columns), for example `--variant sysroot`. The option is disabled unless explicitly supplied. When it fits, the label sits on the left of the selected subtitle row and the subtitle on the right, wrapped in `■` markers (for example `■ sysroot ■          Wireless freedom`); otherwise it appears centered in the upper separator. It never rewrites logo or custom-file artwork. Control characters, invalid UTF-8 and overlong labels are rejected.

The release line is read from `/etc/openwrt_release`; it can also be hardcoded at
build time via the `RELEASE_NAME` define (see the Makefile).

## <sub>Dependencies</sub>

 - [common_cpp](https://github.com/oskarirauta/common_cpp.git)
 - [usage_cpp](https://github.com/oskarirauta/usage_cpp.git)

## <sub>Building</sub>

```
git submodule update --init --recursive
make
```

Requires Linux and a C++17 (or newer) compiler.
