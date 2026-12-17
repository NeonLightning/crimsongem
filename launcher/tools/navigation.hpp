#pragma once
#include <QtWidgets>
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

// Send only Qt events to the focused launcher control. Never inject OS input.
// Posting also lets the timer continue polling inside a modal dialog.
class LauncherNavigation final : public QObject {
  QTimer timer;
  QElapsedTimer repeat;
  QHash<SDL_JoystickID, SDL_GameController *> pads;
  bool initialized{};
  int held{};
  int delay{};
  QPointer<QWidget> active;
  QWidget &home;

  static void post(QWidget *target, int key) {
    for (auto type : {QEvent::KeyPress, QEvent::KeyRelease})
      QCoreApplication::postEvent(target,
                                  new QKeyEvent(type, key, Qt::NoModifier));
  }
  static int command(SDL_GameController *pad) {
    auto pressed = [&](SDL_GameControllerButton b) {
      return SDL_GameControllerGetButton(pad, b) != 0;
    };
    if (pressed(SDL_CONTROLLER_BUTTON_B) || pressed(SDL_CONTROLLER_BUTTON_BACK))
      return Qt::Key_Escape;
    if (pressed(SDL_CONTROLLER_BUTTON_A) ||
        pressed(SDL_CONTROLLER_BUTTON_START))
      return Qt::Key_Return;
    if (pressed(SDL_CONTROLLER_BUTTON_LEFTSHOULDER))
      return Qt::Key_PageUp;
    if (pressed(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER))
      return Qt::Key_PageDown;
    if (pressed(SDL_CONTROLLER_BUTTON_X))
      return Qt::Key_Backspace;
    if (pressed(SDL_CONTROLLER_BUTTON_Y))
      return Qt::Key_Tab;
    if (pressed(SDL_CONTROLLER_BUTTON_DPAD_UP))
      return Qt::Key_Up;
    if (pressed(SDL_CONTROLLER_BUTTON_DPAD_DOWN))
      return Qt::Key_Down;
    if (pressed(SDL_CONTROLLER_BUTTON_DPAD_LEFT))
      return Qt::Key_Left;
    if (pressed(SDL_CONTROLLER_BUTTON_DPAD_RIGHT))
      return Qt::Key_Right;
    int x = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX);
    int y = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY);
    if (x == -32768 && y == -32768)
      return 0;
    if (std::max(std::abs(x), std::abs(y)) < 16000)
      return 0;
    if (std::abs(x) > std::abs(y))
      return x < 0 ? Qt::Key_Left : Qt::Key_Right;
    return y < 0 ? Qt::Key_Up : Qt::Key_Down;
  }
  void poll() {
    SDL_PumpEvents();
    SDL_FlushEvents(SDL_JOYAXISMOTION, SDL_CONTROLLERDEVICEREMAPPED);
    for (auto it = pads.begin(); it != pads.end();) {
      if (SDL_GameControllerGetAttached(it.value())) {
        ++it;
        continue;
      }
      SDL_GameControllerClose(it.value());
      it = pads.erase(it);
    }
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
      auto id = SDL_JoystickGetDeviceInstanceID(i);
      if (id >= 0 && !pads.contains(id) && SDL_IsGameController(i)) {
        if (auto *pad = SDL_GameControllerOpen(i)) {
          pads.insert(id, pad);
          active.clear();
        }
      }
    }
    if (pads.isEmpty())
      return;
    SDL_GameControllerUpdate();
    auto *window = QApplication::activeWindow();
    auto *focus = QApplication::focusWidget();
    int key = 0;
    for (auto *pad : pads)
      if ((key = command(pad)))
        break;
    if (!window || !focus || !home.isVisible() ||
        QGuiApplication::applicationState() != Qt::ApplicationActive ||
        active != window) {
      active = window;
      held = key;
      delay = -1;
      return;
    }
    if (!key) {
      held = 0;
      return;
    }
    if (held == key) {
      if (delay < 0 || repeat.elapsed() < delay)
        return;
      delay = 105;
    } else {
      if (held && (key == Qt::Key_Return || key == Qt::Key_Escape))
        return;
      delay = (key >= Qt::Key_Left && key <= Qt::Key_Down) ? 380 : -1;
    }
    held = key;
    repeat.restart();
    post(focus, key);
  }

  bool eventFilter(QObject *object, QEvent *event) override {
    if (event->type() != QEvent::KeyPress)
      return false;
    auto *w = qobject_cast<QWidget *>(object);
    if (!w || w != QApplication::focusWidget() ||
        QApplication::activePopupWidget())
      return false;
    auto *e = static_cast<QKeyEvent *>(event);
    if (e->modifiers() &
        (Qt::AltModifier | Qt::ControlModifier | Qt::MetaModifier))
      return false;
    int key = e->key();
    auto *window = w->window();
    if (key == Qt::Key_PageDown || key == Qt::Key_PageUp) {
      bool next = key == Qt::Key_PageDown;
      if (auto *tabs = window->findChild<QTabWidget *>();
          tabs && tabs->isVisible()) {
        tabs->setCurrentIndex(
            (tabs->currentIndex() + (next ? 1 : -1) + tabs->count()) %
            tabs->count());
        tabs->tabBar()->setFocus(Qt::TabFocusReason);
      } else
        post(w, next ? Qt::Key_Tab : Qt::Key_Backtab);
      return true;
    }
    if (auto *files = qobject_cast<QFileDialog *>(window)) {
      if (key == Qt::Key_Backspace && !qobject_cast<QLineEdit *>(w)) {
        auto dir = files->directory();
        if (dir.cdUp())
          files->setDirectory(dir);
        return true;
      }
      return false;
    }
    if (qobject_cast<QLineEdit *>(w) || qobject_cast<QPlainTextEdit *>(w))
      return false;
    if (key == Qt::Key_K)
      key = Qt::Key_Return;
    if (key == Qt::Key_L)
      key = Qt::Key_Escape;
    if (key == Qt::Key_Escape) {
      if (!e->isAutoRepeat())
        window->close();
      return true;
    }
    if (key == Qt::Key_Return || key == Qt::Key_Enter) {
      if (e->isAutoRepeat())
        return true;
      if (auto *button = qobject_cast<QAbstractButton *>(w))
        button->click();
      else if (auto *combo = qobject_cast<QComboBox *>(w))
        combo->showPopup();
      else if (qobject_cast<QListWidget *>(w)) {
        if (auto *load = window->findChild<QPushButton *>("action"))
          load->click();
      } else
        post(w, Qt::Key_Tab);
      return true;
    }
    const bool horizontal = key == Qt::Key_Left || key == Qt::Key_Right;
    const bool vertical = key == Qt::Key_Up || key == Qt::Key_Down;
    if (!horizontal && !vertical)
      return false;
    bool next = key == Qt::Key_Right || key == Qt::Key_Down;
    if (horizontal) {
      if (auto *combo = qobject_cast<QComboBox *>(w)) {
        combo->setCurrentIndex(std::clamp(
            combo->currentIndex() + (next ? 1 : -1), 0, combo->count() - 1));
        return true;
      }
      if (qobject_cast<QSlider *>(w) || qobject_cast<QTabBar *>(w))
        return false;
    }
    if (auto *list = qobject_cast<QListWidget *>(w); list && vertical) {
      int row = list->currentRow() + (next ? 1 : -1);
      if (row >= 0 && row < list->count())
        return false;
    }
    post(w, next ? Qt::Key_Tab : Qt::Key_Backtab);
    return true;
  }

public:
  explicit LauncherNavigation(QWidget &window) : home(window) {
    qApp->installEventFilter(this);
    SDL_SetMainReady();
    // Qt owns the window. Gate delivery on Qt focus above.
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    initialized = SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER) == 0;
    if (initialized) {
      connect(&timer, &QTimer::timeout, this, [this] { poll(); });
      timer.start(16);
    }
  }
  ~LauncherNavigation() override {
    timer.stop();
    for (auto *pad : pads)
      SDL_GameControllerClose(pad);
    if (initialized)
      SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER);
  }
};
