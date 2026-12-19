// SPDX-License-Identifier: LGPL-2.1-or-later
/***************************************************************************
 *   Copyright (c) 2008 Jürgen Riegel <juergen.riegel@web.de>              *
 *                                                                         *
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU Library General Public License (LGPL)   *
 *   as published by the Free Software Foundation; either version 2 of     *
 *   the License, or (at your option) any later version.                   *
 *   for detail see the LICENCE text file.                                 *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful,            *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with FreeCAD; if not, write to the Free Software        *
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
 *   USA                                                                   *
 *                                                                         *
 ***************************************************************************/

#include <FCConfig.h>

#if defined(FC_OS_WIN32)
# include <io.h>
# include <windows.h>
#endif

#if HAVE_CONFIG_H
# include <config.h>
#endif  // HAVE_CONFIG_H

#include <Base/Version.h>

#include <cstdio>
#include <format>
#include <map>
#include <memory>
#include <stdexcept>

#include <QApplication>
#include <QLocale>
#include <QMessageBox>
#include <QStandardPaths>

// FreeCAD header
#include <App/Application.h>
#include <App/CommandLine.h>
#include <App/ProcessArguments.h>
#include <Base/ConsoleObserver.h>
#include <Base/CrashReporter/WindowsCrashReporter.h>
#include <Base/Interpreter.h>
#include <Base/Parameter.h>
#include <Base/Exception.h>
#include <Gui/Application.h>


const auto sBanner = std::format(
    "(C) 2001-{} FreeCAD contributors\n"
    "FreeCAD is free and open-source software licensed under the terms of LGPL2+ license.\n\n",
    Base::FCVersionInfo::CopyrightYear()
);


class Redirection
{
public:
    Redirection(FILE* f)
        : fi(Base::FileInfo::getTempFileName())
        , file(f)
    {
#ifdef WIN32
        FILE* ptr = _wfreopen(fi.toStdWString().c_str(), L"w", file);
#else
        FILE* ptr = freopen(fi.filePath().c_str(), "w", file);
#endif
        if (!ptr) {
            std::cerr << "Failed to reopen file" << std::endl;
        }
    }
    ~Redirection()
    {
        fclose(file);
        fi.deleteFile();
    }

private:
    Base::FileInfo fi;
    FILE* file;
};

static bool inGuiMode()
{
    // if console option is set then run in cmd mode
    if (App::Application::Config()["Console"] == "1") {
        return false;
    }
    return App::Application::Config()["RunMode"] == "Gui"
        || App::Application::Config()["RunMode"] == "Internal";
}

#if defined(FC_OS_LINUX) || defined(FC_OS_BSD)
static bool desktopFileIsAvailable(const QString& desktopFileName)
{
    const QString desktopFile = desktopFileName + QStringLiteral(".desktop");
    return !QStandardPaths::locate(QStandardPaths::ApplicationsLocation, desktopFile).isEmpty();
}
#else
static bool desktopFileIsAvailable(const QString&)
{
    return true;
}
#endif

// The QApplication already exists when the failure occurs after the splash has been shown.
// Replace it by a plain one, as it expects a main window which never comes.
static std::unique_ptr<QApplication> ensureQApplication(App::ProcessArguments& arguments)
{
    Gui::Application::destroyApplication();
    qInstallMessageHandler(nullptr);
    return std::make_unique<QApplication>(arguments.argc(), arguments.argv());
}

static void displayCritical(const QString& msg, bool preformatted = true)
{
    if (inGuiMode()) {
        QString appName = QString::fromStdString(App::Application::getExecutableName());
        QString title = QObject::tr("Initialization of %1 failed").arg(appName);
        QString text = preformatted ? QStringLiteral("<pre>%1</pre>").arg(msg) : msg;
        QMessageBox::critical(nullptr, title, text);
    }
    else {
        std::cerr << msg.toStdString();
    }
}

#if defined(FC_OS_WIN32)
static void connectStartupStream(FILE* stream)
{
    if (_fileno(stream) >= 0) {
        return;
    }

    // A Windows GUI executable does not automatically attach to the launching console.
    if (GetConsoleCP() != 0 || AttachConsole(ATTACH_PARENT_PROCESS)) {
        std::freopen("CONOUT$", "w", stream);
    }
}
#endif

static App::ProcessArguments captureProcessArguments(int argc, char** argv)
{
#if defined(FC_OS_WIN32)
    // QCoreApplication provides the Unicode Windows command line.  Copy it
    // while the temporary application is alive; ProcessArguments will keep
    // an owned UTF-8 argument list for the later startup stages.
    int qtArgc = argc;
    QCoreApplication app(qtArgc, argv);
    std::vector<std::string> arguments;
    const QStringList qtArguments = app.arguments();
    arguments.reserve(qtArguments.size());
    for (const auto& argument : qtArguments) {
        arguments.push_back(argument.toUtf8().toStdString());
    }
    return App::ProcessArguments(std::move(arguments));
#else
    return App::ProcessArguments(std::vector<std::string>(argv, argv + argc));
#endif
}

int main(int argc, char** argv)
{
#if defined(FC_OS_LINUX) || defined(FC_OS_BSD)
    setlocale(LC_ALL, "");       // use native environment settings
    setlocale(LC_NUMERIC, "C");  // except for numbers to not break XML import
    // See https://github.com/FreeCAD/FreeCAD/issues/16724

    // Make sure to setup the Qt locale system before setting LANG and LC_ALL to C.
    // which is needed to use the system locale settings.
    (void)QLocale::system();
    // See https://forum.freecad.org/viewtopic.php?f=18&t=20600
    // See Gui::Application::startApplication()
    putenv("LC_NUMERIC=C");
    putenv("PYTHONPATH=");
#elif defined(FC_OS_MACOSX)
    (void)QLocale::system();
    putenv("PYTHONPATH=");
#elif defined(__MINGW32__)
    const char* mingw_prefix = getenv("MINGW_PREFIX");
    const char* py_home = getenv("PYTHONHOME");
    if (!py_home && mingw_prefix) {
        _putenv_s("PYTHONHOME", mingw_prefix);
    }
#else
    _putenv("PYTHONPATH=");
    // https://forum.freecad.org/viewtopic.php?f=4&t=18288
    // https://forum.freecad.org/viewtopic.php?f=3&t=20515
    const char* fc_py_home = getenv("FC_PYTHONHOME");
    if (fc_py_home) {
        _putenv_s("PYTHONHOME", fc_py_home);
    }
    else {
        _putenv("PYTHONHOME=");
    }
#endif

#if defined(FC_OS_WIN32)
    // we need to force Coin not to use Freetype in order to find installed fonts on Windows
    // see https://forum.freecad.org/viewtopic.php?p=485142#p485016
    _putenv("COIN_FORCE_FREETYPE_OFF=1");

#endif

    const App::ProcessArguments processArguments = captureProcessArguments(argc, argv);
    auto pythonArguments = processArguments;

    // Name and Version of the Application
    App::Application::Config()["ExeName"] = "FreeCAD";
    App::Application::Config()["ExeVendor"] = "FreeCAD";
    App::Application::Config()["AppDataSkipVendor"] = "true";
    App::Application::Config()["MaintainerUrl"] = "https://freecad.org";

    // set the banner (for logging and console)
    App::Application::Config()["CopyrightInfo"] = sBanner;
    App::Application::Config()["AppIcon"] = "freecad";
    App::Application::Config()["SplashScreen"] = "freecadsplash";
    App::Application::Config()["StartWorkbench"] = "PartDesignWorkbench";
    // App::Application::Config()["HiddenDockWindow"] = "Property editor";
    App::Application::Config()["SplashAlignment"] = "Top";
    App::Application::Config()["SplashTextColor"] = "#418FDE";
    App::Application::Config()["SplashWarningColor"] = "#CA333B";
    App::Application::Config()["SplashInfoColor"] = "#212529";
    App::Application::Config()["SplashInfoPosition"] = "6,75";
    App::Application::Config()["DesktopFileName"] = "org.freecad.FreeCAD";

#if defined(FC_OS_LINUX) || defined(FC_OS_BSD)
    const QString desktopFileName = qEnvironmentVariable("FREECAD_DESKTOP_FILE");
    if (!desktopFileName.isEmpty()) {
        App::Application::Config()["DesktopFileName"] = desktopFileName.toStdString();
    }
#endif

    // the QApplication keeps argc and argv, they must outlive it
    auto qtArguments = processArguments;
    bool guiStarted = false;
    try {
        // Init phase ===========================================================
        // sets the default run mode for FC, starts with gui if not overridden in InitConfig...
        App::Application::Config()["RunMode"] = "Gui";
        App::Application::Config()["Console"] = "0";
        App::Application::Config()["LoggingConsole"] = "1";

        const auto options
            = App::parseCommandLine(processArguments, App::Application::Config()["ExeName"]);
        if (options.console) {
            App::Application::Config()["Console"] = "1";
            App::Application::Config()["RunMode"] = "Cmd";
        }

        // Inits the Application from the already parsed command line.
        const App::StartupResult startup
            = App::Application::initConfiguration(options, pythonArguments);
        if (startup.shouldExit()) {
#if defined(FC_OS_WIN32)
            connectStartupStream(stdout);
#endif
            std::cout << startup.message;
            exit(0);
        }
#if defined(FC_OS_WIN32)
# ifdef _MSC_VER
        // *Not* installed on mingw, etc.
        Base::CrashReporter::WindowsCrashReporter::install(
            App::Application::getUserAppDataDir() + "CrashReports"
        );
# endif
#endif
        // To set the window icon on Wayland, the desktop file has to be available to the
        // compositor. Qt also uses the desktop file name to register with the portal registry.
        const QString desktopFileName = QString::fromStdString(
            App::Application::Config()["DesktopFileName"]
        );
        if (desktopFileIsAvailable(desktopFileName)) {
            QGuiApplication::setDesktopFileName(desktopFileName);
        }
        std::map<std::string, std::string>::iterator it = App::Application::Config().find(
            "NavigationStyle"
        );
        if (it != App::Application::Config().end()) {
            ParameterGrp::handle hGrp = App::GetApplication().GetParameterGroupByPath(
                "User parameter:BaseApp/Preferences/View"
            );
            // if not already defined do it now (for the very first start)
            std::string style = hGrp->GetASCII("NavigationStyle", it->second.c_str());
            hGrp->SetASCII("NavigationStyle", style.c_str());
        }

        Gui::Application::initApplication();

        // Create the QApplication and show the splash before initializing the Python interpreter
        // and running the init scripts of all modules, the slowest part of the init phase
        if (inGuiMode()) {
            if (!Gui::Application::startApplication(qtArguments)) {
                // another instance took over
                App::Application::destruct();
                return 0;
            }
            guiStarted = true;
        }

        App::Application::initModules(options, pythonArguments);

        // Only if 'RunMode' is set to 'Gui' do the replacement
        if (App::Application::Config()["RunMode"] == "Gui") {
            Base::Interpreter().replaceStdOutput();
        }
    }
    catch (const Base::UnknownProgramOption& e) {
#if defined(FC_OS_WIN32)
        connectStartupStream(stderr);
#endif
        std::cerr << e.what();
        exit(1);
    }
    catch (const Base::Exception& e) {
        // Popup an own dialog box instead of that one of Windows. Qt has already removed the
        // options it handled from qtArguments, so use a fresh copy.
        auto dialogArguments = processArguments;
        auto app = ensureQApplication(dialogArguments);
        QString appName = QString::fromStdString(App::Application::getExecutableName());
        QString msg = QObject::tr("While initializing %1 the following exception occurred: '%2'\n\n")
                          .arg(appName, QString::fromUtf8(e.what()));
        if (Py_IsInitialized()) {
            msg += QObject::tr("Python is searching for its files in the following directories:\n%1\n\n")
                       .arg(QString::fromStdString(Base::Interpreter().getPythonPath()));
        }
        else {
            msg += QObject::tr("Python has not initialized yet.\n\n");
        }
        msg += QObject::tr("Python version information:\n%1\n")
                   .arg(QString::fromLatin1(Py_GetVersion()));
        const char* pythonhome = getenv("PYTHONHOME");
        if (pythonhome) {
            msg += QObject::tr("\nThe environment variable PYTHONHOME is set to '%1'.")
                       .arg(QString::fromUtf8(pythonhome));
            msg += QObject::tr(
                "\nSetting this environment variable might cause Python to fail. "
                "Please contact your administrator to unset it on your system.\n\n"
            );
        }
        else {
            msg += QObject::tr(
                "\nPlease contact the application's support team for more information.\n\n"
            );
        }

        displayCritical(msg, false);
        return 100;
    }
    catch (...) {
        // Popup an own dialog box instead of that one of Windows. Qt has already removed the
        // options it handled from qtArguments, so use a fresh copy.
        auto dialogArguments = processArguments;
        auto app = ensureQApplication(dialogArguments);
        QString appName = QString::fromStdString(App::Application::getExecutableName());
        QString msg = QObject::tr(
                          "Unknown runtime error occurred while initializing %1.\n\n"
                          "Please contact the application's support team for more information.\n\n"
        )
                          .arg(appName);
        displayCritical(msg, false);
        return 101;
    }

    // Run phase ===========================================================
    Base::RedirectStdOutput stdcout;
    Base::RedirectStdLog stdclog;
    Base::RedirectStdError stdcerr;
    std::streambuf* oldcout = std::cout.rdbuf(&stdcout);
    std::streambuf* oldclog = std::clog.rdbuf(&stdclog);
    std::streambuf* oldcerr = std::cerr.rdbuf(&stdcerr);

    try {
        if (guiStarted) {
            Gui::Application::runApplication();
        }
        else {
            App::Application::runApplication();
        }
    }
    catch (const Base::SystemExitException& e) {
        exit(e.getExitCode());
    }
    catch (const Base::Exception& e) {
        e.reportException();
        exit(1);
    }
    catch (const std::exception& e) {
        Base::Console().error("Application unexpectedly terminated: {}\n", e.what());
        exit(1);
    }
    catch (...) {
        Base::Console().error("Application unexpectedly terminated\n");
        exit(1);
    }

    std::cout.rdbuf(oldcout);
    std::clog.rdbuf(oldclog);
    std::cerr.rdbuf(oldcerr);

    // Destruction phase ===========================================================
    Base::Console().log("{} terminating...\n", App::Application::getExecutableName());

    // cleans up
    App::Application::destruct();

    Base::Console().log("{} completely terminated\n", App::Application::getExecutableName());

    return 0;
}
