<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Sim Equation.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L249) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L257) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L266) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L275) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L289) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L302) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L311) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L321) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L336) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L361) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Sim Equation is an equation simulator game | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L387) |
| R2.2 | The goal of the player is to have an equation: an equation is yippee, no equation is yuck | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L393) |
| R2.3 | The game is played by clicking with the mouse: a click anywhere in the game gives an equation | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L403) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](sim_equation.png) |

## 3. Equation

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with an equation | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L415), [2](sim_equation.png) |
| R3.2 | The equation does not last forever: each second, it has a chance of 1 in 10 to disappear | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L422) |
| R3.3 | Time passes in the game in steps of one second | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L437) |
| R3.4 | When there is no equation, it stays away until the player clicks | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L449) |
| R3.5 | Without an equation, the girl only has a beer | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L458), [2](screenshots/without_equation.png) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The screen shows a girl that holds an equation | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L468), [2](sim_equation.png) |
| R4.2 | The screen looks different with and without an equation | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L477) |
| R4.3 | At the start of the game, the girl says 'Make me happy!' | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L487), [2](sim_equation.png) |
| R4.4 | After a click, the girl says 'Yippee! An equation!' | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L494) |
| R4.5 | When the equation has disappeared, the girl says 'Yuck! No equation!' | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L502) |
| R4.6 | The screen has a fixed size of 1815 x 818 pixels | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L510) |
| R4.7 | In the desktop version, the title of the window is 'Sim Equation' | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L518) |
| R4.8 | The image of the girl is AI generated, to prevent copyright issues | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L525), [2](sim_equation.png) |
| R4.9 | The image of the girl shows a stereotypical pretty and young adult Oktoberfest girl, as this is part of the joke of the game | Done | [1](sim_equation.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/sim_equation> | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L533) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L539) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L545) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L552) |
| R5.5 | Sim Equation has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L559) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L574) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L588) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L595) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L602) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/sim-equation) | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L609) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L615) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L622) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L630) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L637) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L643) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L649) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L655) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L661) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L667) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L673) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L684) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L692) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L699) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L706) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L714) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L721), [2](screenshots/with_equation.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/sim_equation/blob/main/sim_equation_test.cpp#L738), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/sim_equation/issues/1) |

<!-- markdownlint-enable MD013 -->
