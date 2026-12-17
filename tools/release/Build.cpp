#include "kit_version.hpp"
#include <QtCore>
#include "cso.hpp"
#include <cstdio>
#include <deque>
#include <memory>
#ifdef _WIN32
constexpr auto ext = ".exe";
#else
constexpr auto ext = "";
#endif
static void info(QString line) {
  fprintf(stderr, "%s\n", line.toUtf8().constData());
  fflush(stderr);
}
static void require(bool ok, QString reason) {
  if (!ok)
    throw std::runtime_error(reason.toStdString());
}
static QByteArray read(QString name) {
  QFile f(name);
  require(f.open(QIODevice::ReadOnly), "Cannot read " + name);
  return f.readAll();
}
static void save(QString name, QByteArray data) {
  QSaveFile f(name);
  require(f.open(QIODevice::WriteOnly) && f.write(data) == data.size() &&
              f.commit(),
          "Cannot write " + name);
}
static void finish(QProcess &p) {
  bool done = p.waitForFinished(-1);
  auto log = p.readAll();
  if (!log.isEmpty())
    info(QString::fromLocal8Bit(log));
  require(done && p.exitStatus() == QProcess::NormalExit && !p.exitCode(),
          p.program() + " failed: " + p.errorString());
}
int main(int argc, char **argv) try {
  QCoreApplication app(argc, argv);
  auto root = app.applicationDirPath();
#ifndef _WIN32
  if (qEnvironmentVariableIsSet("CGS_PACKAGE_ROOT"))
    root = qEnvironmentVariable("CGS_PACKAGE_ROOT");
#endif
  auto args = app.arguments();

  args.removeFirst();
  const bool play = args.value(0) == "--play";
  const bool prepare = args.value(0) == "--prepare";
  const bool managed = qEnvironmentVariable("RECOMPLAUNCHER") == "1" ||
                       qEnvironmentVariableIsSet("RECOMPLAUNCHER_DATA");
  // Skip Easy Setup invokes the release entry point without manifest flags.
  if (managed && !prepare && !play) {
    QProcess launcher;
    launcher.setProcessChannelMode(QProcess::ForwardedChannels);
#ifndef _WIN32
    qputenv("QT_PLUGIN_PATH", root.toUtf8());
    qputenv("QT_QPA_PLATFORM_PLUGIN_PATH", (root + "/platforms").toUtf8());
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
      qputenv("QT_QPA_PLATFORM", "xcb");
#endif
    launcher.start(root + "/Crimson Gem Saga Launcher" + ext, args);
    require(launcher.waitForFinished(-1) &&
                launcher.exitStatus() == QProcess::NormalExit,
            "Could not run the game launcher");
    return launcher.exitCode();
  }
  if (prepare || play)
    args.removeFirst();
  auto data = managed ? QDir::fromNativeSeparators(
                            qEnvironmentVariable("RECOMPLAUNCHER_DATA"))
                      : root;
  require(!data.isEmpty() && QDir::isAbsolutePath(data),
          "Set RECOMPLAUNCHER_DATA to an absolute directory");
  QString input;
  if (!play && !args.empty()) {
    require(args.size() == 1, "Specify one ISO or CSO");
    input = args.first();
    if (input.startsWith("--game="))
      input.remove(0, 7);
    require(!input.isEmpty(), "wrong-input game Choose a PSP ISO or CSO");
    input = QFileInfo(input).absoluteFilePath();
  }
  const QString kit = root + "/.support/";
  require(QDir(kit).exists(), "Missing offline kit");
  require(QDir().mkpath(data + "/.support") &&
              QDir::setCurrent(data + "/.support"),
          "Cannot open data directory");
  const auto path = [&](QString p) {
    return QDir::toNativeSeparators(QDir::cleanPath(kit + p));
  };
  const QByteArray version = kitBuildVersion;
  const QString executable = data + "/crimsongem" + ext;
  auto ready = [&] {
    return QFileInfo(executable).size() > 0 &&
           QFileInfo("guest_image.bin").size() > 0 &&
           QFileInfo("relocations.bin").size() > 0 &&
           QFileInfo("game/disc/PSP_GAME/USRDIR/asto2.dat").size() > 0 &&
           QFileInfo("game/original/disc.iso").size() == 878641152 &&
           QFile::exists("complete") && QFile::exists("build.version") &&
           read("build.version") == version;
  };
  if (play) {
    require(ready(), "Run setup before playing");
    QProcess game;
    game.setProcessChannelMode(QProcess::ForwardedChannels);
#ifdef _WIN32
    qputenv("PATH", (root + ";" + qEnvironmentVariable("PATH")).toLocal8Bit());
    game.start(executable, args);
#else
    game.start(root + "/Play", args);
#endif
    require(game.waitForFinished(-1) &&
                game.exitStatus() == QProcess::NormalExit,
            "Game failed to run");
    return game.exitCode();
  }
  QDir().mkpath("logs");
  QLockFile lock("logs/build.lock");
  require(lock.tryLock(), "Another build is running");
#ifdef _WIN32
  qputenv("PATH", (path("sdk/bin") + ";" + path("..") + ";" +
                   qEnvironmentVariable("SystemRoot") + "\\System32")
                      .toLocal8Bit());
#else
  qputenv("PATH", path("sdk/bin").toLocal8Bit());
#endif
  for (auto v : {"GCC_EXEC_PREFIX", "COMPILER_PATH", "LIBRARY_PATH",
                 "CPLUS_INCLUDE_PATH", "CPATH"})
    qunsetenv(v);
  const bool existing = QFile::exists("game/project.toml");
  if (input.isEmpty() && existing)
    input = QFileInfo("game/original/disc.iso").absoluteFilePath();
  std::unique_ptr<QTemporaryFile> expanded;
  if (input.endsWith(".cso", Qt::CaseInsensitive)) {
    info("progress 0.01 Expanding CSO...");
    QFile source(input);
    expanded = std::make_unique<QTemporaryFile>(QDir::current().absoluteFilePath("disc-XXXXXX.iso"));
    require(expanded->open(), "Cannot create temporary ISO");
    if (!source.open(QIODevice::ReadOnly) || !cso::expand(source, *expanded)) {
      require(expanded->error() == QFileDevice::NoError, "Cannot write temporary ISO. Check free space.");
      info("wrong-input game Choose a valid US 1.00 CSO v1 image.");
      return 3;
    }
    input = expanded->fileName();
    expanded->close();
  }
  {
    QFile iso(input);
    info("progress 0.03 Verifying US 1.00 ISO...");
    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!iso.open(QIODevice::ReadOnly) || iso.size() != 878641152 ||
        !hash.addData(&iso) ||
        hash.result().toHex() != "5cab0a721bb149ba4c5662628b2a5a10428e179b38171"
                                 "e8f32ad7d5a067c62b6") {
      info("wrong-input game Select the US 1.00 Crimson Gem Saga ISO or CSO "
           "(ULUS10400).");
      return 3;
    }
    iso.close();
  }
  if (ready()) {
    info("progress 1 Already built");
    return 0;
  }
  for (auto marker : {"complete", "build.version"})
    require(!QFile::exists(marker) || QFile::remove(marker),
            "Cannot reset build status");
  if (managed) {
    QDir().mkpath("fonts");
    QString font = "fonts/DejaVuSansCondensed.ttf";
    save(font, read(path(font)));
  }
  if (!existing) {
    qputenv("PSPRECOMP_TOOLCHAIN_ROOT",
            path("source/toolchain/psprism").toLocal8Bit());
    qputenv("PSPRECOMP_PSPDECRYPT",
            path(QString("bin/pspdecrypt") + ext).toLocal8Bit());
    info("progress 0.06 Extracting disc and translating the game locally...");
    QProcess p;
    p.setProcessChannelMode(QProcess::MergedChannels);
    p.start(path(QString("bin/psprism") + ext),
            {"init", input, "--display-name", "Crimson Gem Saga",
             "--project-name", "crimsongem", "--output",
             QFileInfo("new-game").absoluteFilePath(), "--extract-disc", "-y"});
    finish(p);
    expanded.reset();
    QDir old("game");
    if (old.exists()) {
      for (auto f : old.entryList(QDir::Files, QDir::Name))
        if (f.endsWith(".txt"))
          QFile::copy("game/" + f, "new-game/" + f);
      require(old.entryList(QDir::Dirs | QDir::NoDotAndDotDot).isEmpty(),
              "Existing data in game directory. Back up before setup.");
      require(
          QDir().rename(
              "game", "settings-" +
                          QString::number(QDateTime::currentMSecsSinceEpoch())),
          "Cannot preserve settings");
    }
    require(QDir().rename("new-game", "game"),
            "Cannot install the generated project");
  }
  require(read("game/project.toml").contains("ULUS10400") &&
              QFileInfo("game/disc/PSP_GAME/USRDIR/asto2.dat").size() > 0,
          "Incomplete project");

  info("progress 0.18 Configuring native game...");
  QDir().mkpath("obj");
  auto main = read("game/platform/macos/main.cpp");
  main.replace(
      "const auto resources = executable.parent_path();",
      "const auto resources = executable.parent_path() / \".support\";");
  save("obj/main.cpp", main);
  auto adapter = read("game/platform/macos/platform.cpp");
  auto script = read(path("source/game/CMakeLists.txt"));
  auto a = script.indexOf("    const auto stub ="),
       b = script.indexOf("}\" adapter", a);
  QByteArray hook =
      "bool dispatch_import(State& state, std::uint32_t current_pc) {";
  require(a >= 0 && b > a && adapter.contains(hook), "Import adapter mismatch");
  adapter.replace(hook, hook + "\n" + script.mid(a, b - a + 1));
  save("obj/platform.cpp",
       "#include \"generated.hpp\"\n#include \"player.hpp\"\n" + adapter);
  QStringList flags = {"-std=c++20",
                       "-O2",
                       "-DNDEBUG",
                       "-I" + path("source/toolchain/psprism"),
                       "-Igame",
                       "-Igame/include",
                       "-Igame/src/generated",
                       "-Igame/platform",
                       "-I" + path("source/game/platform/linux"),
                       "-Igame/runtime/include",
                       "-Igame/runtime/include/pspsdk"};
  QString compiler = path(QString("sdk/bin/g++") + ext);
  QStringList link = {"-s", "-o", QString("../crimsongem") + ext};
#ifndef _WIN32
  flags << "--sysroot=" + path("sdk") << "-B" + path("sdk/bin") + "/";
  link << "--sysroot=" + path("sdk") << "-B" + path("sdk/bin") + "/"
       << "-L" + path("lib") << "-Xlinker" << "-rpath-link" << "-Xlinker"
       << path("lib") << "-Wl,-rpath,$ORIGIN/.support/lib";
#else
  flags << "-idirafter" << path("sdk/include") << "-DNOMINMAX"
        << "-Wa,-mbig-obj";
  link << "-B" + QDir::fromNativeSeparators(path("sdk/lib")) + "/"
       << "-L" + path("sdk/lib") << "-mwindows";
#endif
  QStringList files;
  for (auto f : QDir("game/src/generated")
                    .entryList({"native_unity_*.cpp"}, QDir::Files))
    files << "game/src/generated/" + f;
  require(!files.empty(), "No generated translation units");
  files << "game/src/generated/dispatch.cpp" << "obj/main.cpp"
        << "obj/platform.cpp";
  std::deque<std::unique_ptr<QProcess>> jobs;
  int i = 0;
  for (auto f : files) {
    auto obj = "obj/" + QFileInfo(f).baseName() + ".o";
    link << obj;
    info("progress " + QString::number(0.2 + 0.7 * i / files.size()) +
         " Compiling " + f);
    info(QString("Building CXX %1/%2 %3").arg(++i).arg(files.size()).arg(f));
    auto &p = jobs.emplace_back(std::make_unique<QProcess>());
    p->setProcessChannelMode(QProcess::MergedChannels);
    p->start(compiler, flags + QStringList{"-c", f, "-o", obj});
    if (jobs.size() >= size_t(qBound(1, QThread::idealThreadCount(), 5))) {
      finish(*jobs.front());
      jobs.pop_front();
    }
  }
  for (auto &p : jobs)
    finish(*p);
  info("progress 0.92 Linking CXX executable...");
#ifdef _WIN32
  link << path("lib/runtime.a") << path("lib/libSDL2.dll.a")
       << path("lib/libSDL2_image.dll.a") << path("lib/libSDL2_ttf.dll.a")
       << "-lopengl32" << "-lxaudio2_9" << "-lole32" << "-lshell32"
       << "-luser32";
  for (auto n : {"avcodec", "avformat", "avutil", "swscale"})
    link << path("lib/" + QString(n) + ".lib");
#else
  link << path("lib/libRengokuRuntime.a") << path("lib/librengoku_atrac.a")
       << "-lSDL2" << "-lSDL2_image" << "-lSDL2_ttf" << "-lGL" << "-lavcodec"
       << "-lavformat" << "-lavutil" << "-lswscale";
#endif
  QProcess ld;
  ld.setProcessChannelMode(QProcess::MergedChannels);
  ld.start(compiler, link);
  finish(ld);
  for (QString f : {"guest_image.bin", "relocations.bin"})
    save(f, read("game/src/generated/" + f));
  save("build.version", version);
  save("complete", "ULUS10400\n");
  info("progress 1 Build complete.");
  return 0;
} catch (const std::exception &e) {
  info(e.what());
  return 1;
}
