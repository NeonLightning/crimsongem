#include "kit_version.hpp"
#include "glove.hpp"
#include <QtWidgets>
#include <signal.h>
#include <sys/stat.h>

static QString readText(const QString &file, int count = 4096) {
  QFile f(file);
  return f.open(QIODevice::ReadOnly)
             ? QString::fromUtf8(f.read(count)).trimmed()
             : QString();
}
static bool present(QString name) {
  QFileInfo f(name);
  return f.isFile() && f.isReadable() && f.size() > 0;
}
static bool prepared() {
  return readText("game/project.toml").contains("disc_id = \"ULUS10400\"") &&
         present("game/disc/PSP_GAME/USRDIR/asto2.dat") &&
         present("game/original/disc.iso");
}
static bool ready() {
#ifdef BUILDER
  if (readText("build.version") != kitBuildVersion)
    return false;
#endif
  return prepared() && readText("complete") == "ULUS10400" &&
         present("../crimsongem") &&
         QFileInfo("../crimsongem").isExecutable() &&

         QFileInfo("guest_image.bin").size() == 3048612 &&
         QFileInfo("relocations.bin").size() == 199488;
}
class Palace : public QWidget {
public:
  QPixmap tree, logo;
  bool working = false;
  void reload() {
    tree = QPixmap("game/disc/PSP_GAME/PIC1.PNG");
    logo = QPixmap("game/disc/PSP_GAME/PIC0.PNG").copy(48, 0, 215, 149);
    setWindowIcon(QIcon("game/disc/PSP_GAME/ICON0.PNG"));
    update();
  }
  void closeEvent(QCloseEvent *e) override {
    if (working) {
      e->ignore();
      return;
    }
    QWidget::closeEvent(e);
  }
  void paintEvent(QPaintEvent *) override {
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    const int w = width(), h = height(), panel = 290, left = w - panel - 42;
    bool compact = w < 690;
    QLinearGradient dusk(0, 0, 0, h);
    dusk.setColorAt(0, QColor("#58506b"));
    dusk.setColorAt(1, QColor("#160d25"));
    p.fillRect(rect(), dusk);
    if (!tree.isNull()) {
      auto s = tree.size().scaled(size(), Qt::KeepAspectRatioByExpanding);
      p.drawPixmap(QRect(((compact ? w : left) - s.width()) / 2,
                         (h - s.height()) / 2, s.width(), s.height()),
                   tree);
    }
    QLinearGradient mist(0, 0, 0, h);
    mist.setColorAt(0, QColor(38, 19, 50, 73));
    mist.setColorAt(.45, QColor(31, 18, 48, 25));
    mist.setColorAt(1, QColor(15, 9, 27, 224));
    p.fillRect(rect(), mist);
    QLinearGradient side(0, 0, w, 0);
    side.setColorAt(.29, QColor(35, 16, 36, 0));
    side.setColorAt(.72, QColor(57, 13, 26, 215));
    side.setColorAt(1, QColor("#2b0b15"));
    p.fillRect(rect(), side);
    for (int i = 0; i < 64; i++) {
      int x = 22 + ((i * 4999 + 121) % (w - 42)),
          y = 22 + ((i * i * 79 + 57) % (h - 44));
      QRadialGradient g(x, y, 6);
      g.setColorAt(0, QColor(255, 252, 172, 180));
      g.setColorAt(.3, QColor(249, 238, 120, 50));
      g.setColorAt(1, Qt::transparent);
      p.fillRect(x - 6, y - 6, 12, 12, g);
    }
    for (int i : {9, 13}) {
      p.setPen(i == 9 ? QColor("#423248") : QColor("#dfc69b"));
      p.drawRect(rect().adjusted(i, i, -i - 1, -i - 1));
    }
    for (int x : {13, w - 14})
      for (int y : {13, h - 14}) {
        p.save();
        p.translate(x, y);
        p.rotate(45);
        p.setBrush(QColor("#b42032"));
        p.setPen(QColor("#47314e"));
        p.drawRect(-5, -5, 10, 10);
        p.restore();
      }
    int center = compact ? w / 2 : left / 2 + 10, base = compact ? 49 : h * .46,
        lw = compact ? 98 : qMin(410, left - 62);
    if (!logo.isNull()) {
      p.drawPixmap(QRect(center - lw / 2, base - lw * 149 / 430, lw, lw * 149 / 215), logo);
    } else {
      QFont f("DejaVu Serif");
      f.setPixelSize(qMin(39, lw / 11));
      f.setBold(true);
      p.setFont(f);
      p.setPen(QColor("#fff1c4"));
      p.drawText(QRect(center - lw / 2, base - 30, lw, 60), Qt::AlignCenter,
                 "Crimson Gem Saga");
    }
    if (!compact) {
      QFont small("DejaVu Sans");
      small.setPixelSize(12);
      small.setLetterSpacing(QFont::AbsoluteSpacing, 2);
      p.setFont(small);
      p.setPen(QColor("#ebd6ad"));
      p.drawText(QRect(16, h - 63, left - 12, 24), Qt::AlignCenter,
                 "PSP    ◆    US 1.00    ◆    LINUX");
    }
  }
};
class Command : public QPushButton {
public:
  Command(QString text) : QPushButton(text) {
    setFixedHeight(44);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setCursor(Qt::PointingHandCursor);
  }
  void keyPressEvent(QKeyEvent *e) override {
    if (e->isAutoRepeat() &&
        (e->key() == Qt::Key_Space || e->key() == Qt::Key_Return ||
         e->key() == Qt::Key_Enter))
      return;
    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
      click();
      return;
    }
    if (e->key() == Qt::Key_Down || e->key() == Qt::Key_Up) {
      focusNextPrevChild(e->key() == Qt::Key_Down);
      return;
    }
    QPushButton::keyPressEvent(e);
  }
  void paintEvent(QPaintEvent *) override {
    QPainter p(this);
    const bool on = isEnabled() && window()->focusWidget() == this;
    auto edge = [&](int i, QColor c) {
      int l = i, r = width() - i - 1, t = i, b = height() - i - 1;
      p.setPen(Qt::NoPen);
      p.setBrush(c);
      p.drawPolygon(QPolygon{{l + 5, t},
                             {r - 5, t},
                             {r, t + 5},
                             {r, b - 5},
                             {r - 5, b},
                             {l + 5, b},
                             {l, b - 5},
                             {l, t + 5}});
    };
    edge(0, QColor("#160f20"));
    edge(2, on || underMouse() ? QColor("#fff3bc") : QColor("#bca5b9"));
    edge(4, isDown()       ? QColor("#daae38")
            : on           ? QColor("#ffce68")
            : underMouse() ? QColor("#7051af")
                           : QColor(66, 53, 98));
    p.setFont(font());
    p.setPen(on            ? QColor("#24162d")
             : isEnabled() ? QColor("#fffbee")
                           : QColor("#928aa0"));
    p.drawText(rect(), Qt::AlignCenter, text());
    if (on) {
      int y = 12;
      for (auto s : story::hand) {
        for (int i = 0; s[i]; i++)
          if (s[i] != ' ')
            p.fillRect(width() - 39 + i * 2, y, 2, 2,
                       s[i] == '#'   ? Qt::black
                       : s[i] == 's' ? Qt::gray
                                     : Qt::white);
        y += 2;
      }
    }
  }
};
#include "settings.hpp"
#include "states.hpp"
#include "navigation.hpp"

static void styleLauncher(QWidget &window) {
  window.setStyleSheet(
      R"(QWidget{color:#fff9ed;font:15px "DejaVu Sans Condensed"} QTabWidget::pane,QTabBar::tab{background:#483869;padding:10px} QTabBar::tab:selected{background:#ffce68;color:#34131a} QDialog,QMessageBox,QComboBox QAbstractItemView{background:#231936;selection-background-color:#ffdf00;selection-color:#24172e} QPushButton,QComboBox,QLineEdit,QPlainTextEdit{background:#483869;border:1px solid #e6be80;padding:7px 11px} QPushButton:focus,QPushButton:hover,QComboBox:focus{background:#ffce68;color:#34131a} QSlider:focus{border:1px solid #ffce68} QTabBar::tab:selected:focus{border:2px solid white} QListWidget:focus{border:2px solid #ffce68} QPushButton:disabled{color:#a392a7} QPlainTextEdit{font:13px monospace} QFrame#card{background:rgba(31,21,54,235);border:1px solid #d5b78d;border-radius:6px} QLabel#eyebrow{color:#e3c697;font: bold 12px "DejaVu Sans";letter-spacing:2px} QProgressBar{background:#180d20;border:0} QProgressBar::chunk{background:#ffda59})");
}
int main(int argc, char **argv) {
  umask(0077);
  QApplication app(argc, argv);
  QDir base(app.applicationDirPath());
#ifdef BUILDER
  // Installed tools stay in the kit. The manual setup UI uses the same
  // writable location as Easy Setup, including saves, logs and preferences.
  const QDir kit(base.filePath(".support"));
  const bool managed = qEnvironmentVariable("RECOMPLAUNCHER") == "1" ||
                       qEnvironmentVariableIsSet("RECOMPLAUNCHER_DATA");
  if (managed) {
    const QString data = QDir::fromNativeSeparators(qEnvironmentVariable("RECOMPLAUNCHER_DATA"));
    if (data.isEmpty() || !QDir::isAbsolutePath(data) ||
        !QDir().mkpath(data + "/.support"))
      return 1;
    base = QDir(data);
  }
#endif
  if (!base.cd(".support") || !QDir::setCurrent(base.absolutePath())) {
    QMessageBox::critical(nullptr, "Crimson Gem Saga",
                          "Missing .support folder. Keep both executables and "
                          ".support together in build/linux.");
    return 1;
  }
  QDir().mkpath("logs");
  QLockFile lock("logs/launcher.lock");
  if (!lock.tryLock(0)) {
    QMessageBox::warning(nullptr, "Crimson Gem Saga",
                         "Launcher already open or logs folder unavailable.");
    return 1;
  }
  QSettings prefs("launcher.ini", QSettings::IniFormat);
  Palace window;
  LauncherNavigation navigation(window);
  window.setWindowTitle("Crimson Gem Saga Launcher");
  window.reload();
  styleLauncher(window);
  QGridLayout layout(&window);
  layout.setContentsMargins(30, 24, 32, 24);
  auto card = new QFrame;
  card->setObjectName("card");
  card->setFixedWidth(290);
  auto stack = new QVBoxLayout(card);
  stack->setContentsMargins(19, 19, 19, 17);
  stack->setSpacing(8);
  auto label = [&](QString text) {
    auto l = new QLabel(text);
    l->setAlignment(Qt::AlignCenter);
    l->setWordWrap(true);
    stack->addWidget(l);
    return l;
  };
  auto heading = label("◆   MAIN MENU   ◆");
  heading->setObjectName("eyebrow");
  auto status = label("");
  status->setFixedHeight(48);
  status->setTextFormat(Qt::PlainText);
  auto progress = new QProgressBar;
  progress->setRange(0, 0);
  progress->setFixedHeight(4);
  progress->setTextVisible(false);
  progress->hide();
  stack->addWidget(progress);
  auto action = [&](QString text) {
    auto b = new Command(text);
    b->setStyleSheet("font: bold 17px 'DejaVu Sans Condensed'");
    stack->addWidget(b);
    return b;
  };
  auto primary = action("Run"), states = action("Save States"),
       options = action("Settings"), setup = action("Game setup"),
       details = action("Details");
  auto hint = label("");
  hint->setStyleSheet("color:#eed6af;font-size:13px");
  layout.addWidget(card, 0, 0);
  window.setMinimumSize(370, 468);
  window.resize(900, 520);
  class Alignment : public QObject {
  public:
    QGridLayout &grid;
    QWidget *panel;
    Alignment(QGridLayout &g, QWidget *p) : grid(g), panel(p) {}
    bool eventFilter(QObject *o, QEvent *e) override {
      if (e->type() == QEvent::Resize) {
        bool compact = static_cast<QResizeEvent *>(e)->size().width() < 690;
        grid.setContentsMargins(24, compact ? 83 : 22, compact ? 24 : 42, 22);
        grid.setAlignment(panel, (compact ? Qt::AlignHCenter : Qt::AlignRight) |
                                     Qt::AlignVCenter);
      }
      return QObject::eventFilter(o, e);
    }
  } alignment(layout, card);
  window.installEventFilter(&alignment);
  QString iso =
      prefs.value("iso").toString();
  QProcess job;
  job.setWorkingDirectory(base.absolutePath());
  job.setProcessChannelMode(QProcess::MergedChannels);
  QFile history("logs/launcher.log");
  QDialog logDialog(&window);
  logDialog.setWindowModality(Qt::WindowModal);
  logDialog.setWindowTitle("Launcher details");
  logDialog.resize(640, 380);
  QVBoxLayout logLayout(&logDialog);
  QPlainTextEdit log;
  log.setReadOnly(true);
  log.setMaximumBlockCount(1200);
  logLayout.addWidget(&log);
  log.setPlainText(readText(history.fileName(), 128000));
  if (log.toPlainText().isEmpty())
    log.setPlainText("No launcher activity yet.");
  QPushButton closeLog("Close");
  logLayout.addWidget(&closeLog);
  QObject::connect(&closeLog, &QPushButton::clicked, &logDialog,
                   &QDialog::hide);
  QObject::connect(details, &QPushButton::clicked, [&] { logDialog.show(); });
  auto resumePath = [&] {
    return prefs.value("autoload", true).toBool() ? latestState() : QString();
  };
  auto idle = [&](QString message = QString(), bool error = false) {
    const bool installed = ready(),
               canBuild = prepared() || QFileInfo(iso).isFile();
    window.working = false;
    progress->hide();
    heading->setText(error       ? "◆   ATTENTION   ◆"
                     : installed ? "◆   MAIN MENU   ◆"
                                 : "◆   GAME SETUP   ◆");
    status->setStyleSheet(error ? "color:#ffbd9c" : "color:#fff4df");
    status->setText(!message.isEmpty() ? message
                    : installed        ? "Ready to play"
                    : canBuild         ? "Build the game to begin."
                                       : "Select a US 1.00 ISO or CSO.");
    const QString state = installed ? resumePath() : QString();
    primary->setToolTip(
        state.isEmpty() ? QString() : "Load " + saveTitle(QFileInfo(state)));
    primary->setText(installed  ? (state.isEmpty() ? "Run" : "Continue")
                     : canBuild ? "Build"
                                : "Select ISO or CSO");
    hint->setText(installed ? "↑ ↓ Move    Enter / A Select    Esc / B Back"
                            : "Enter / A Select    Esc / B Back");
    primary->setEnabled(true);
    setup->setEnabled(true);
    states->setEnabled(installed);
    options->setEnabled(installed);
    primary->setFocus();
  };
  auto busy = [&](QString stage) {
    window.working = true;
    progress->show();
    status->setText(stage);
    status->setStyleSheet("color:#fff4df");
    primary->setEnabled(false);
    setup->setEnabled(false);
    options->setEnabled(false);
    states->setEnabled(false);
    heading->setText("◆   PLEASE WAIT   ◆");
    primary->setText("Working…");
  };
  auto record = [&](QByteArray data) {
    if (history.isOpen()) {
      history.write(data);
      history.flush();
    }
    log.appendPlainText(QString::fromLocal8Bit(data).trimmed());
  };
  auto clearLog = [&] {
    log.clear();
    history.close();
    history.open(QIODevice::WriteOnly | QIODevice::Truncate);
  };
  QObject::connect(&job, &QProcess::readyRead, [&] {
    auto data = job.readAll();
    record(data);
    if (data.contains("Configuring"))
      status->setText("Configuring the Linux build…");
    if (data.contains("Building CXX"))
      status->setText("Compiling the game…");
    if (data.contains("Linking CXX executable"))
      status->setText("Linking the game…");
  });
  QObject::connect(&job, &QProcess::finished,
                   [&](int code, QProcess::ExitStatus how) {
                     if (!window.working)
                       return;
                     history.close();
                     window.reload();
                     if (code == 0 && how == QProcess::NormalExit && ready())
                       idle("Build complete. Ready to play.");
                     else if (code == 3)
                       idle("Choose a valid US 1.00 ISO or CSO v1.", true);
                     else
                       idle("Build failed. Check Details and retry.", true);
                   });
  QObject::connect(&job, &QProcess::errorOccurred,
                   [&](QProcess::ProcessError e) {
                     if (e == QProcess::FailedToStart) {
                       record(job.errorString().toUtf8());
                       history.close();
                       idle("Cannot start build. Check Details.", true);
                     }
                   });
  auto build = [&] {
    if (window.working)
      return;
    QStringList args;
    if (!prepared()) {
      if (!QFileInfo(iso).isFile()) {
        idle("Select an ISO or CSO in Game setup.", true);
        return;
      }
      args << iso;
    }
    clearLog();
    busy(args.isEmpty() ? "Preparing the build…"
                        : "Verifying the image and extracting files…");
#ifdef BUILDER
    if (managed)
      args.prepend("--prepare");
    job.start(QDir::cleanPath(kit.filePath(BUILDER)), args);
#else
    job.start(base.filePath("scripts/build-game.sh"), args);
#endif
  };
  auto configure = [&] {
    QDialog d(&window);
    d.setWindowTitle("Game setup");
    QVBoxLayout box(&d);
    box.setContentsMargins(22, 22, 22, 22);
    box.addWidget(new QLabel("Crimson Gem Saga    •    PSP    •    US 1.00"));
    bool retained = prepared();
    auto explanation =
        new QLabel(retained ? "The local disc copy is ready. Rebuilding keeps "
                              "your saves and settings."
                            : "Choose your US 1.00 ISO or CSO v1. The first build "
                              "can take several minutes.");
    explanation->setWordWrap(true);
    box.addWidget(explanation);
    QLineEdit path(retained ? base.filePath("game/original/disc.iso") : iso);
    path.setReadOnly(true);
    path.setFocusPolicy(Qt::NoFocus);
    path.setCursorPosition(0);
    box.addWidget(&path);
    QPushButton browse("Select ISO or CSO");
    if (!retained)
      box.addWidget(&browse);
    QDialogButtonBox buttons(QDialogButtonBox::Cancel);
    auto go = buttons.addButton(retained ? "Rebuild" : "Build",
                                QDialogButtonBox::AcceptRole);
    box.addWidget(&buttons);
    go->setEnabled(retained || QFileInfo(iso).isFile());
    if (!retained)
      browse.setFocus();
    else
      go->setFocus();
    QObject::connect(&browse, &QPushButton::clicked, [&] {
      QFileDialog picker(&d, "Select Crimson Gem Saga", path.text(),
                         "PSP disc images (*.iso *.ISO *.cso *.CSO)");
      // Use a Qt view so controller events also reach the file browser.
      picker.setOption(QFileDialog::DontUseNativeDialog);
      picker.setFileMode(QFileDialog::ExistingFile);
      picker.setViewMode(QFileDialog::Detail);
      picker.setStyleSheet(
          "QAbstractItemView{background:#231936;color:#fff9ed;"
          "selection-background-color:#ffce68;selection-color:#24172e}"
          "QHeaderView::section{background:#483869;color:#fff9ed;padding:4px}"
          "QAbstractItemView:focus,QLineEdit:focus,QToolButton:focus{border:2px solid #ffce68}");
      QTimer::singleShot(0, &picker, [&picker] {
        if (auto *tree = picker.findChild<QTreeView *>("treeView"))
          tree->setFocus(Qt::TabFocusReason);
      });
      if (picker.exec() == QDialog::Accepted && !picker.selectedFiles().isEmpty()) {
        path.setText(picker.selectedFiles().first());
        go->setEnabled(true);
        go->setFocus();
      }
    });
    QObject::connect(&buttons, &QDialogButtonBox::rejected, &d,
                     &QDialog::reject);
    QObject::connect(&buttons, &QDialogButtonBox::accepted, &d,
                     &QDialog::accept);
    d.resize(500, 205);
    if (d.exec()) {
      if (!retained) {
        iso = path.text();
        prefs.setValue("iso", iso);
      }
      build();
    }
  };
  QObject::connect(setup, &QPushButton::clicked, configure);
  QTimer poll;
  QElapsedTimer elapsed;
  qint64 pid = 0;
  bool loadingState = false;
  QObject::connect(&poll, &QTimer::timeout, [&] {
    const auto trace = readText("logs/startup.log", 32768);
    if (pid <= 0 || ::kill(pid, 0) != 0) {
      poll.stop();
      pid = 0;
      log.setPlainText(trace.isEmpty()
                           ? "No startup output. Check the game executable and "
                             "system libraries, then rebuild in Game setup."
                           : trace);
      idle("Game closed during startup. Check Details.", true);
      return;
    }
    if ((!loadingState || trace.contains("[savestate] loaded ")) &&
        trace.contains("presentation renderer=") &&
        trace.contains("entering module_start") && elapsed.elapsed() > 1400) {
      poll.stop();
      window.working = false;
      logDialog.hide();
      window.close();
      return;
    }
    if (elapsed.elapsed() > 15000) {
      poll.stop();
      log.setPlainText(trace.isEmpty()
                           ? "No startup output. Check the game executable and "
                             "system libraries, then rebuild in Game setup."
                           : trace);
      window.working = false;
      progress->hide();
      status->setText("Startup unconfirmed. Check Details.");
      heading->setText("◆   ATTENTION   ◆");
      primary->setText("Check again");
      primary->setEnabled(true);
    }
  });
  auto launch = [&](const QString &state) {
    if (window.working)
      return;
    if (pid > 0 && ::kill(pid, 0) == 0) {
      busy("Checking game startup…");
      elapsed.restart();
      poll.start(200);
      return;
    }
    if (!ready()) {
      if (prepared() || QFileInfo(iso).isFile())
        build();
      else
        configure();
      return;
    }
    loadingState = !state.isEmpty();
    if (loadingState && !compatibleState(state)) {
      idle("State unavailable. Check Save States.", true);
      return;
    }
    busy(loadingState ? "Loading save state…" : "Starting Crimson Gem Saga…");
    log.clear();
    QProcess game;
    game.setArguments(gameArguments(prefs, state));
    game.setProgram(base.filePath("../crimsongem"));
    game.setWorkingDirectory(base.absolutePath());
    game.setProcessChannelMode(QProcess::MergedChannels);
    game.setStandardOutputFile(base.filePath("logs/startup.log"),
                               QIODevice::Truncate);
#ifdef BUILDER
    if (managed) {
      game.setProgram(QDir::cleanPath(kit.filePath(BUILDER)));
      game.setArguments(QStringList{"--play"} + game.arguments() + app.arguments().mid(1));
      game.start();
      if (!game.waitForStarted()) {
        idle("Could not start the game. Check Details.", true);
        return;
      }
      // Keep the process RecompLauncher watches alive through game exit.
      window.hide();
      const bool finished = game.waitForFinished(-1);
      app.exit(finished && game.exitStatus() == QProcess::NormalExit ? game.exitCode() : 1);
      return;
    }
#endif
    if (!game.startDetached(&pid)) {
      log.setPlainText(game.errorString());
      pid = 0;
      idle("Could not start the game. Check Details.", true);
      return;
    }
    elapsed.restart();
    poll.start(200);
  };
  QObject::connect(primary, &QPushButton::clicked,
                   [&] { launch(resumePath()); });
  QObject::connect(options, &QPushButton::clicked, [&] {
    settings(&window, prefs);
    idle();
  });
  QObject::connect(states, &QPushButton::clicked, [&] {
    bool requested = false;
    browseStates(&window, [&](QString state) {
      requested = true;
      launch(state);
    });
    if (!requested)
      idle();
  });
  idle();
  window.show();
  return app.exec();
}
