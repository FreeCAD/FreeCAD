#!/bin/bash

set -e
set -x

conda_env="FreeCAD.app/Contents/Resources"

mkdir -p ${conda_env}

cp -a ../../../.pixi/envs/default/* ${conda_env}

# delete unnecessary stuff
rm -rf ${conda_env}/include
find ${conda_env} -name \*.a -delete
rm -rf ${conda_env}/conda-meta
rm -rf ${conda_env}/doc
rm -rf ${conda_env}/etc/conda
rm -rf ${conda_env}/lib/clang
rm -rf ${conda_env}/lib/gcc
rm -rf ${conda_env}/lib/libclang-cpp.*.dylib
rm -rf ${conda_env}/lib/libclang.*.dylib
rm -rf ${conda_env}/lib/libLLVM.*.dylib
rm -rf ${conda_env}/lib/node_modules
rm -rf ${conda_env}/lib/perl5
rm -rf ${conda_env}/lib/python*/site-packages/pandas/tests
rm -rf ${conda_env}/lib/python*/site-packages/pre_commit
rm -rf ${conda_env}/lib/python*/site-packages/pycparser
rm -rf ${conda_env}/lib/python*/site-packages/pyright
rm -rf ${conda_env}/lib/python*/site-packages/qtpy/tests
rm -rf ${conda_env}/lib/python*/site-packages/tests
rm -rf ${conda_env}/lib/qt6/bin
rm -rf ${conda_env}/libexec/gcc
rm -rf ${conda_env}/libexec/git-core
rm -rf ${conda_env}/man
rm -rf ${conda_env}/share/cmake
rm -rf ${conda_env}/share/cmake-*
rm -rf ${conda_env}/share/emacs
rm -rf ${conda_env}/share/git-core
rm -rf ${conda_env}/share/git-gui
rm -rf ${conda_env}/share/gitk
rm -rf ${conda_env}/share/gitweb
rm -rf ${conda_env}/share/info
rm -rf ${conda_env}/share/man
rm -rf ${conda_env}/share/perl5
rm -rf ${conda_env}/share/swig
rm -rf ${conda_env}/share/vim

# Also delete symlinks whose target no longer exists
find ${conda_env} -type l ! -exec test -e {} \; -delete

mv ${conda_env}/bin ${conda_env}/bin_tmp
mkdir ${conda_env}/bin
cp ${conda_env}/bin_tmp/freecad ${conda_env}/bin/
cp ${conda_env}/bin_tmp/freecadcmd ${conda_env}/bin
cp ${conda_env}/bin_tmp/ccx ${conda_env}/bin/
cp ${conda_env}/bin_tmp/python ${conda_env}/bin/
cp ${conda_env}/bin_tmp/pip ${conda_env}/bin/
cp ${conda_env}/bin_tmp/pyside6-rcc ${conda_env}/bin/
cp ${conda_env}/bin_tmp/gmsh ${conda_env}/bin/
cp ${conda_env}/bin_tmp/dot ${conda_env}/bin/
cp ${conda_env}/bin_tmp/unflatten ${conda_env}/bin/
if [ -f "${conda_env}/bin_tmp/branding.xml" ]; then
    mv "${conda_env}/bin_tmp/branding.xml" "${conda_env}/bin/"
fi
rm -rf ${conda_env}/bin_tmp

${conda_env}/bin/dot -c

sed -i '1s|.*|#!/usr/bin/env python|' ${conda_env}/bin/{pip,pyside6-rcc}

# copy resources
cp resources/* ${conda_env}

# fix problematic rpaths and reexport_dylibs for signing
# see https://github.com/FreeCAD/FreeCAD/issues/10144#issuecomment-1836686775
# and https://github.com/FreeCAD/FreeCAD-Bundle/pull/203
# and https://github.com/FreeCAD/FreeCAD-Bundle/issues/375
python fix_macos_lib_paths.py ${conda_env} -r --build-prefix ../../../.pixi/envs/default

# make FreeCAD the bundle executable so macOS associates the process with the bundle
mkdir -p FreeCAD.app/Contents/MacOS
mv ${conda_env}/bin/freecad FreeCAD.app/Contents/MacOS/FreeCAD
ln -s ../../MacOS/FreeCAD ${conda_env}/bin/freecad
install_name_tool -add_rpath @executable_path/../Resources/lib FreeCAD.app/Contents/MacOS/FreeCAD
codesign --force --sign - FreeCAD.app/Contents/MacOS/FreeCAD

# Add deployment target suffix to artifact name (e.g., "-macOS11" or "-macOS15")
deploy_target="${MACOS_DEPLOYMENT_TARGET:-11.0}"
version_name="FreeCAD_${BUILD_TAG}-macOS${deploy_target%%.*}-$(uname -m)"

echo -e "\################"
echo -e "version_name:  ${version_name}"
echo -e "################"

# Extract Apple-compliant bundle version from version.json
# For dev/weekly builds, append a "d" + ISO week number suffix (e.g. "1.2.0d12")
# per Apple's CFBundleVersion spec for development builds
bundle_version=$(python3 -c "
import json, datetime
d = json.load(open('../../../version.json'))
v = f'{d[\"version_major\"]}.{d[\"version_minor\"]}.{d[\"version_patch\"]}'
suffix = d.get('version_suffix', '')
if suffix:
    week = datetime.date.today().isocalendar()[1]
    v += f'd{week}'
print(v)
")

cp Info.plist.template ${conda_env}/../Info.plist
sed -i "s/FREECAD_BUNDLE_VERSION/${bundle_version}/" ${conda_env}/../Info.plist

# Match the name Qt uses for branded builds.
app_name=$("${conda_env}/bin/freecadcmd" --get-config Application)
if [ -z "$app_name" ]; then
    app_name=$("${conda_env}/bin/freecadcmd" --get-config ExeName)
fi
if [[ -z "$app_name" || "$app_name" == */* || "$app_name" == *:* ]]; then
    echo "Invalid macOS application name: $app_name" >&2
    exit 1
fi
plutil -insert CFBundleName -string "$app_name" "${conda_env}/../Info.plist"
plutil -insert CFBundleDisplayName -string "$app_name" "${conda_env}/../Info.plist"

pixi list -e default > FreeCAD.app/Contents/packages.txt
sed -i '1s/.*/\nLIST OF PACKAGES:/' FreeCAD.app/Contents/packages.txt

echo "Checking the FreeCAD bundle executable..."
app_home=$(FreeCAD.app/Contents/MacOS/FreeCAD --get-config AppHomePath)
if [ "$app_home" != "$(cd "$conda_env" && pwd -P)/" ]; then
    echo "Unexpected FreeCAD home path: $app_home" >&2
    exit 1
fi

echo "Running FreeCAD command-line smoke test..."
if ! "${conda_env}/bin/freecadcmd" --safe-mode --version; then
    echo "FreeCAD command-line smoke test failed; the macOS bundle cannot start."
    exit 1
fi

echo "Running FreeCAD bundled Pivy smoke test..."
if ! "${conda_env}/bin/freecadcmd" --safe-mode --console "import pivy; from pivy import coin; print(pivy.__file__); print(coin.SoDB.getVersion())"; then
    echo "FreeCAD bundled Pivy smoke test failed; the macOS bundle cannot import the bundled Coin/Pivy runtime."
    exit 1
fi

# Remove __pycache__ folders and .pyc files, including those written by the smoke tests
find . -path "*/__pycache__/*" -delete
find . -name "*.pyc" -type f -delete

# move plugins into their final location (Library only exists for macOS < 15.0 builds)
if [ -d "${conda_env}/Library" ]; then
    mv ${conda_env}/Library ${conda_env}/..
fi

# move App Extensions (PlugIns) to the correct location for macOS registration
if [ -d "${conda_env}/PlugIns" ]; then
    mv ${conda_env}/PlugIns ${conda_env}/..
fi

# Keep the filename in sync with the display name for Finder and Cmd+Tab.
bundle="${app_name}.app"
if [[ "$bundle" != FreeCAD.app ]]; then
    if [[ -e "$bundle" ]]; then
        echo "Bundle already exists: $bundle" >&2
        exit 1
    fi
    mv FreeCAD.app "./$bundle"
fi

if [[ "${MACOS_SIGN_RELEASE}" == "true" ]]; then
    entitlements="entitlements.plist"
    if [[ "${MACOS_ALLOW_DEBUGGER}" == "true" ]]; then
        entitlements="$(mktemp)"
        cp entitlements.plist "${entitlements}"
        /usr/libexec/PlistBuddy -c "Add :com.apple.security.get-task-allow bool true" "${entitlements}"
    fi
    # create the signed dmg
    ../../scripts/macos_sign_and_notarize.zsh -p "FreeCAD" -k ${MACOS_SIGNING_KEY_ID} \
        -n "$bundle" -v "$app_name" -e "${entitlements}" -o "${version_name}.dmg"
else
    # Ad-hoc sign for local builds (required for QuickLook extensions to register)
    if [ -d "$bundle/Contents/PlugIns" ]; then
        echo "Ad-hoc signing App Extensions with entitlements..."
        codesign --force --sign - \
            --entitlements ../../../src/MacAppBundle/QuickLook/modern/ThumbnailExtension.entitlements \
            "$bundle/Contents/PlugIns/FreeCADThumbnailExtension.appex"
        codesign --force --sign - \
            --entitlements ../../../src/MacAppBundle/QuickLook/modern/PreviewExtension.entitlements \
            "$bundle/Contents/PlugIns/FreeCADPreviewExtension.appex"
    fi
    echo "Ad-hoc signing app bundle..."
    codesign --force --sign - "$bundle/Contents/packages.txt"
    quicklook="$bundle/Contents/Library/QuickLook/QuicklookFCStd.qlgenerator/Contents/MacOS/QuicklookFCStd"
    if [ -f "$quicklook" ]; then
        codesign --force --sign - "$quicklook"
    fi
    codesign --force --sign - "$bundle"

    # create the dmg
    dmgbuild -s dmg_settings.py -Dapp_name="$bundle" "$app_name" "${version_name}.dmg"
fi

if [[ "${UPLOAD_RELEASE}" == "true" ]]; then
    for attempt in 1 2 3 4 5; do
        if gh release upload --clobber ${BUILD_TAG} "${version_name}.dmg"; then
            break
        fi
        if [[ $attempt -eq 5 ]]; then
            echo "Failed to upload release after 5 attempts" >&2
            exit 1
        fi
        echo "Upload attempt $attempt failed, retrying in $((attempt * 10))s..."
        sleep $((attempt * 10))
    done
fi
