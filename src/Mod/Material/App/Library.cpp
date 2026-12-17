// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2023 David Carter
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#include <string>

#include <App/Application.h>

#include "Exceptions.h"
#include "Library.h"

#include <QDir>
#include <QFile>

using namespace Materials;

std::optional<QString> Materials::detail::builtInLibraryDir(const ParameterGrp& resources,
                                                            const QString& subdir)
{
    if (!resources.GetBool("UseBuiltInMaterials", true)) {
        return std::nullopt;
    }

    const auto path = QString::fromStdString(App::Application::getResourceDir())
        + QStringLiteral("Mod/Material/Resources/") + subdir;

    // An empty canonical path can make the loader scan the working directory.
    if (!QDir(path).exists()) {
        Base::Console().warning(
            "Built-in material library not found at '{}'. FreeCAD installation may be incomplete.\n",
            path.toStdString()
        );
        return std::nullopt;
    }

    return path;
}

TYPESYSTEM_SOURCE(Materials::Library, Base::BaseClass)

Library::Library(const QString& libraryName, const QString& iconPath, bool readOnly)
    : _name(libraryName)
    , _readOnly(readOnly)
    , _caseSensitive(true)
    , _local(false)
{
    setIcon(iconPath);
}

Library::Library(const QString& libraryName, const QByteArray& icon, bool readOnly)
    : _name(libraryName)
    , _icon(icon)
    , _readOnly(readOnly)
    , _caseSensitive(true)
    , _local(false)
{}

Library::Library(const QString& libraryName,
                 const QString& dir,
                 const QString& iconPath,
                 bool readOnly)
    : _name(libraryName)
    , _directory(canonical(dir))
    , _readOnly(readOnly)
    , _local(false)
{
    setIcon(iconPath);
    setCaseSensitivity();
}

QByteArray Library::getIcon(const QString& iconPath)
{
    QFile file(iconPath);
    if (!file.open(QIODevice::ReadOnly)) {
        Base::Console().log("Failed to open icon file '{}'\n", iconPath.toStdString());
        return QByteArray();  // Return an empty QByteArray if file opening fails
    }

    QByteArray data = file.readAll();
    file.close();
    return data;
}

void Library::setIcon(const QString& iconPath)
{
    _icon = getIcon(iconPath);
}

bool Library::isLocal() const
{
    return _local;
}

void Library::setLocal(bool local)
{
    _local = local;
}

QString Library::getDirectory() const
{
    return _directory;
}

void Library::setDirectory(const QString& directory)
{
    _directory = canonical(directory);
    setCaseSensitivity();
}

void Library::setCaseSensitivity()
{
    _caseSensitive = true;
    if (QDir(_directory).exists()) {
        auto upper = _directory.toUpper();
        auto lower = _directory.toLower();
        if ((_directory != upper) && QDir(upper).exists()) {
            _caseSensitive = false;
        }
        else if ((_directory != lower) && QDir(lower).exists()) {
            _caseSensitive = false;
        }
    }
}

Qt::CaseSensitivity Library::caseSensitivity() const
{
    return (_caseSensitive ? Qt::CaseSensitive : Qt::CaseInsensitive);
}

QString Library::getDirectoryPath() const
{
    return QDir(_directory).canonicalPath();
}

bool Library::operator==(const Library& library) const
{
    return (getName() == library.getName()) && (_directory == library._directory);
}

void Library::validate(const Library& remote) const
{
    if (getName() != remote.getName()) {
        throw InvalidLibrary("Library names don't match");
    }
    if (getIcon() != remote.getIcon()) {
        throw InvalidLibrary("Library icons don't match");
    }

    // Local and remote paths will differ
    if (!remote.getDirectory().isEmpty()) {
        throw InvalidLibrary("Remote library should not have a path");
    }

    if (isReadOnly() != remote.isReadOnly()) {
        throw InvalidLibrary("Library readonly settings don't match");
    }
}

QString Library::getLocalPath(const QString& path) const
{
    QString filePath = getDirectoryPath();
    if (!(filePath.endsWith(QStringLiteral("/")) || filePath.endsWith(QStringLiteral("\\")))) {
        filePath += QStringLiteral("/");
    }

    QString clean = QDir::cleanPath(path);
    QString prefix = QStringLiteral("/") + getName();
    if (clean.startsWith(prefix)) {
        // Remove the library name from the path
        filePath += clean.right(clean.length() - prefix.length());
    }
    else {
        filePath += clean;
    }

    return filePath;
}

bool Library::isRoot(const QString& path) const
{
    QString localPath = getLocalPath(path);
    QString cleanPath = getLocalPath(QStringLiteral(""));
    return (cleanPath == localPath);
}

QString Library::getRelativePath(const QString& path) const
{
    QString filePath;
    QString clean = QDir::cleanPath(path);
    QString prefix = QStringLiteral("/") + getName();
    if (clean.startsWith(prefix)) {
        // Remove the library name from the path
        filePath = clean.right(clean.length() - prefix.length());
    }
    else {
        filePath = clean;
    }

    prefix = getDirectoryPath();
    if (filePath.startsWith(prefix, caseSensitivity())) {
        // Remove the library root from the path
        filePath = filePath.right(filePath.length() - prefix.length());
    }

    // Remove any leading '/'
    if (filePath.startsWith(QStringLiteral("/"))) {
        filePath.remove(0, 1);
    }

    return filePath;
}

QString Library::getLibraryPath(const QString& path, const QString& filename) const
{
    QString filePath(path);
    if (filePath.endsWith(filename)) {
        filePath = filePath.left(filePath.length() - filename.length());
    }
    if (filePath.endsWith(QStringLiteral("/"))) {
        filePath = filePath.left(filePath.length() - 1);
    }

    return filePath;
}

QString Library::canonical(const QString& path)
{
    QDir dir(path);
    return dir.canonicalPath();
}
