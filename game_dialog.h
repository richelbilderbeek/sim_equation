#ifndef GAME_DIALOG_H
#define GAME_DIALOG_H

#include <memory>

#include <QDialog>

namespace Ui {
  class game_dialog;
}

class game_dialog : public QDialog
{
  Q_OBJECT

public:

  enum class beer_state { foam, no_foam };

  explicit game_dialog(QWidget *parent = nullptr);
  ~game_dialog();

private:
  std::unique_ptr<Ui::game_dialog> ui;

  beer_state m_beer_state = beer_state::foam;

  void mousePressEvent(QMouseEvent *event) override;

  void timerEvent(QTimerEvent *event) override;
};

#endif // GAME_DIALOG_H
