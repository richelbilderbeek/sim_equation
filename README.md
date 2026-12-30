# Sim Equation

<!-- markdownlint-disable MD013 --><!-- Badges cannot be split up over lines, hence will break 80 characters per line -->

[![Check build](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_build.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_build.yaml)
[![check_links](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_links.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_links.yaml)
[![Check markdown](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_markdown.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_markdown.yaml)
[![Check spelling](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_spelling.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/sim_equation/actions/workflows/check_spelling.yaml)
[![codecov](https://codecov.io/gh/richelbilderbeek/sim_equation/branch/main/graph/badge.svg)](https://app.codecov.io/gh/richelbilderbeek/sim_equation/tree/main)
[![Create Zensical website](https://github.com/richelbilderbeek/sim_equation/actions/workflows/create_zensical_website.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/sim_equation/actions/workflows/create_zensical_website.yaml)

<!-- markdownlint-enable MD013 -->

[Go to the nicely rendered website](https://richelbilderbeek.github.io/sim_equation/).

## Build

Sim Equation needs Qt 6:

```bash
qmake sim_equation.pro
make
```

To build the Debian package, on Debian or Ubuntu:

```bash
sudo apt install build-essential debhelper qt6-base-dev
dpkg-buildpackage --build=binary --no-sign
```

To build the WebAssembly version, do the same with the `qmake` of
Qt for WebAssembly and the matching version of Emscripten.
[build_game.yaml](.github/workflows/build_game.yaml)
shows which versions are used and builds the Linux, Debian, Windows and WebAssembly versions.

## Files used by continuous integration scripts

Filename                                  |Descriptions
------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------
[mlc_config.json](mlc_config.json)        |Configuration of the link checker, use `markdown-link-check --config mlc_config.json --quiet docs/**/*.md` to do link checking locally
[.spellcheck.yml](.spellcheck.yml)        |Configuration of the spell checker, use `pyspelling -c .spellcheck.yml` to do spellcheck locally
[.wordlist.txt](.wordlist.txt)            |Whitelisted words for the spell checker, use `pyspelling -c .spellcheck.yml` to do spellcheck locally
[.markdownlint.jsonc](.markdownlint.jsonc)|Configuration of the markdown linter, use `markdownlint "**/*.md"` to do markdown linting locally. The name of this file is a default name.
[.markdownlintignore](.markdownlintignore)|Files ignored by the markdown linter, use `markdownlint "**/*.md"` to do markdown linting locally. The name of this file is a default name.
