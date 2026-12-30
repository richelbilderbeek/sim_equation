// Tests for Sim Equation
//
// The tests play the game for a short while,
// so that the code coverage is measured.
// Run with: ./sim_equation_test
#include <QtTest>

#include <algorithm>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>

#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QLabel>
#include <QRegularExpression>
#include <QTimerEvent>

#include "game_dialog.h"

namespace {

const QString equation_text{"Yippee!\nAn equation!"};
const QString no_equation_text{"Yuck! No\nequation!"};

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4", "R4.9"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("sim_equation_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "sim_equation_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

QString get_text(const game_dialog& d)
{
  return d.findChild<QLabel*>("label_text")->text();
}

QImage get_picture(const game_dialog& d, const QString& label_name)
{
  return d.findChild<QLabel*>(label_name)->pixmap().toImage();
}

/// The picture as the game shows it
QImage load_picture(const QString& filename)
{
  return QPixmap(":/" + filename).toImage();
}

void click(game_dialog& d) { QTest::mouseClick(&d, Qt::LeftButton); }

/// Let one second pass in the game
void pass_second(game_dialog& d)
{
  QTimerEvent e(0);
  QCoreApplication::sendEvent(&d, &e);
}

/// Let time pass until the equation is gone. Returns the number of seconds
int lose_equation(game_dialog& d)
{
  int n_seconds{0};
  while (get_text(d) != no_equation_text && n_seconds != 10000)
  {
    pass_second(d);
    ++n_seconds;
  }
  return n_seconds;
}

/// Counts the timer events of an object
class timer_counter : public QObject
{
public:
  int m_n_events{0};
  bool eventFilter(QObject *, QEvent * event) override
  {
    if (event->type() == QEvent::Timer) ++m_n_events;
    return false;
  }
};

} // namespace

class sim_equation_test : public QObject
{
  Q_OBJECT

private slots:

  void window_can_be_shown()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
  }

  void window_responds_to_clicks()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    const int n{8};
    for (int x = 0; x != n; ++x)
    {
      for (int y = 0; y != n; ++y)
      {
        const QPoint p(
          (x * w.width()) / n + w.width() / (2 * n),
          (y * w.height()) / n + w.height() / (2 * n)
        );
        QTest::mouseClick(&w, Qt::LeftButton, Qt::NoModifier, p);
      }
    }
    QTest::qWait(100);
    QVERIFY(w.isVisible());
  }

  void window_responds_to_keys()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    const std::vector<Qt::Key> keys = {
      Qt::Key_Left,
      Qt::Key_Right,
      Qt::Key_Up,
      Qt::Key_Down,
      Qt::Key_Space,
      Qt::Key_Return,
      Qt::Key_W,
      Qt::Key_A,
      Qt::Key_S,
      Qt::Key_D
    };
    for (int i = 0; i != 3; ++i)
    {
      for (const auto key: keys)
      {
        QTest::keyClick(&w, key);
        QTest::qWait(10);
      }
    }
    QVERIFY(w.isVisible());
  }

  void equation_disappears_over_time()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    QLabel * const text{w.findChild<QLabel*>("label_text")};
    QVERIFY(text);
    QTest::mouseClick(&w, Qt::LeftButton);
    QCOMPARE(text->text(), QString("Yippee!\nAn equation!"));
    // Each second, the equation has a 1 in 10 chance to disappear
    for (int i = 0; i != 1000 && text->text().startsWith("Yippee"); ++i)
    {
      QTimerEvent e(0);
      QCoreApplication::sendEvent(&w, &e);
    }
    QCOMPARE(text->text(), QString("Yuck! No\nequation!"));
  }

  void game_runs_for_a_while()
  {
    game_dialog w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    QTest::qWait(2000);
    QVERIFY(w.isVisible());
  }

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/sim_equation/(blob/main/sim_equation_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Sim Equation is an equation simulator game
  void game_is_a_sim_equationulator()
  {
    QVERIFY(read("docs/README.md").contains("Sim Equation is an equation simulator game"));
  }

  /// Tests R2.2: The goal of the player is to have an equation: an equation is yippee, no equation is yuck
  void goal_is_an_equation()
  {
    game_dialog d;
    click(d);
    QVERIFY(get_text(d).startsWith("Yippee"));
    lose_equation(d);
    QVERIFY(get_text(d).startsWith("Yuck"));
  }

  /// Tests R2.3: A click anywhere in the game gives an equation
  void click_anywhere_gives_equation()
  {
    game_dialog d;
    for (const QPoint& p: { QPoint(1, 1), QPoint(1813, 816), QPoint(600, 300), QPoint(600, 100) })
    {
      lose_equation(d);
      QTest::mouseClick(&d, Qt::LeftButton, {}, p);
      QCOMPARE(get_text(d), equation_text);
    }
  }

  /// Tests R3.1: The game starts with an equation
  void game_starts_with_equation()
  {
    const game_dialog d;
    QCOMPARE(get_picture(d, "label_beer"), load_picture("equation.png"));
  }

  /// Tests R3.2: Each second, the equation has a chance of 1 in 10 to disappear
  void equation_disappears_with_a_chance_of_one_in_ten()
  {
    game_dialog d;
    int n_seconds{0};
    const int n_equations{500};
    for (int i = 0; i != n_equations; ++i)
    {
      click(d);
      n_seconds += lose_equation(d);
    }
    const double chance{static_cast<double>(n_equations) / n_seconds};
    QVERIFY2(chance > 0.07 && chance < 0.13, qPrintable(QString::number(chance)));
  }

  /// Tests R3.3: Time passes in the game in steps of one second
  void time_passes_in_steps_of_one_second()
  {
    timer_counter counter;
    QElapsedTimer stopwatch;
    stopwatch.start();
    game_dialog d;
    d.installEventFilter(&counter);
    QTRY_COMPARE_WITH_TIMEOUT(counter.m_n_events, 1, 5000);
    QVERIFY(stopwatch.elapsed() >= 900);
  }

  /// Tests R3.4: When there is no equation, it stays away
  void no_equation_stays_no_equation()
  {
    game_dialog d;
    lose_equation(d);
    for (int i = 0; i != 100; ++i) pass_second(d);
    QCOMPARE(get_text(d), no_equation_text);
  }

  /// Tests R3.5: Without an equation, the girl only has a beer
  void without_equation_there_is_a_beer()
  {
    const QImage no_equation{load_picture("no_equation.png").convertToFormat(QImage::Format_ARGB32)};
    QCOMPARE(no_equation.size(), load_picture("equation.png").size());
    // The beer is at the left. The rest is empty
    QCOMPARE(qAlpha(no_equation.pixel(28, 60)), 255);
    QCOMPARE(qAlpha(no_equation.pixel(600, 200)), 0);
  }

  /// Tests R4.1: The screen shows a girl that holds an equation
  void screen_shows_girl_with_equation()
  {
    game_dialog d;
    QCOMPARE(get_picture(d, "label_girl"), load_picture("girl.png"));
    const QRect girl{d.findChild<QLabel*>("label_girl")->geometry()};
    QVERIFY(girl.intersects(d.findChild<QLabel*>("label_beer")->geometry()));
  }

  /// Tests R4.2: The screen looks different with and without an equation
  void screen_looks_different_without_equation()
  {
    game_dialog d;
    click(d);
    const QImage equation{get_picture(d, "label_beer")};
    lose_equation(d);
    QVERIFY(get_picture(d, "label_beer") != equation);
  }

  /// Tests R4.3: At the start of the game, the girl says 'Make me happy!'
  void girl_asks_to_be_made_happy()
  {
    const game_dialog d;
    QVERIFY(get_text(d).contains("Make me happy!"));
  }

  /// Tests R4.4: After a click, the girl says 'Yippee! An equation!'
  void girl_likes_an_equation()
  {
    game_dialog d;
    click(d);
    QCOMPARE(get_text(d), equation_text);
  }

  /// Tests R4.5: When the equation has disappeared, the girl says 'Yuck! No equation!'
  void girl_dislikes_no_equation()
  {
    game_dialog d;
    lose_equation(d);
    QCOMPARE(get_text(d), no_equation_text);
  }

  /// Tests R4.6: The screen has a fixed size of 1815 x 818 pixels
  void screen_has_a_fixed_size()
  {
    const game_dialog d;
    QCOMPARE(d.minimumSize(), QSize(1815, 818));
    QCOMPARE(d.maximumSize(), QSize(1815, 818));
  }

  /// Tests R4.7: In the desktop version, the title of the window is 'Sim Equation'
  void window_has_a_title()
  {
    const game_dialog d;
    QCOMPARE(d.windowTitle(), QString("Sim Equation"));
  }

  /// Tests R4.8: The image of the girl is AI generated
  void girl_is_ai_generated()
  {
    // 'girl.png' is made from this file
    QVERIFY(read("girl.svg").contains("drawn by the AI Claude"));
    QCOMPARE(load_picture("girl.png").size(), QSize(800, 800));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/sim_equation>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/sim_equation\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("sim_equation.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Sim Equation has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    for (const QString filename: { "main.cpp", "game_dialog.cpp", "game_dialog.h" })
    {
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("sim_equation_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/sim_equation.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/sim-equation"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/sim_equation/sim_equation.deb"));
    QVERIFY(read("debian/control").contains("Package: sim-equation"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: sim_equation_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 sim_equation.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./sim_equation_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/sim_equation.css\""));
    const QString style{read("docs/stylesheets/sim_equation.css")};
    for (const QString sprite: { "girl.png", "equation.png", "no_equation.png" })
    {
      QVERIFY2(style.contains("../sprites/" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/sprites/" + sprite) == read_bytes(sprite), qPrintable(sprite));
    }
  }
};

QTEST_MAIN(sim_equation_test)
#include "sim_equation_test.moc"
