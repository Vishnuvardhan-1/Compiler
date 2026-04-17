#!/bin/bash
# Exit on any error
set -e

# Project details
PKG_NAME="unn"
VERSION="1.0.0"
MAINTAINER="Vishnuvardhan"
DESCRIPTION="A custom compiler for the Vishnu language."

# Determine Architecture
ARCH=$(uname -m)
case "$ARCH" in
    x86_64) DEB_ARCH="amd64" ;;
    aarch64) DEB_ARCH="arm64" ;;
    arm*) DEB_ARCH="armhf" ;;
    i*86) DEB_ARCH="i386" ;;
    *) DEB_ARCH="$ARCH" ;;
esac

echo "Building $PKG_NAME version $VERSION for $DEB_ARCH..."

# 1. Compile the compiler from source
echo "Compiling source files..."
mkdir -p build
gcc main.c lexerf.c parserf.c codegeneratorf.c hashmap/hashmapoperators.c -o build/unn -Wall -Wextra
echo "Compilation successful."

# 2. Create the package directory structure
PKG_DIR="${PKG_NAME}-pkg"
echo "Creating package structure in $PKG_DIR..."
mkdir -p "$PKG_DIR/DEBIAN"
mkdir -p "$PKG_DIR/usr/bin"
mkdir -p "$PKG_DIR/usr/share/doc/$PKG_NAME"

# 3. Create DEBIAN/control file
cat <<EOF > "$PKG_DIR/DEBIAN/control"
Package: $PKG_NAME
Version: $VERSION
Architecture: $DEB_ARCH
Maintainer: $MAINTAINER
Depends: libc6
Description: $DESCRIPTION
 This package installs the unn compiler.
EOF

# 4. Create DEBIAN/postinst (Post-installation script)
cat <<EOF > "$PKG_DIR/DEBIAN/postinst"
#!/bin/sh
set -e
echo "Successfully installed \$DPKG_MAINTSCRIPT_PACKAGE."
echo "You can now use the compiler system-wide:"
echo "    unn <input.xyz>"
echo ""
echo "To uninstall later, simply run: sudo dpkg -r \$DPKG_MAINTSCRIPT_PACKAGE"
EOF
chmod 755 "$PKG_DIR/DEBIAN/postinst"

# 5. Create DEBIAN/prerm (Pre-removal script)
cat <<EOF > "$PKG_DIR/DEBIAN/prerm"
#!/bin/sh
set -e
echo "Removing \$DPKG_MAINTSCRIPT_PACKAGE..."
EOF
chmod 755 "$PKG_DIR/DEBIAN/prerm"

# 6. Create README
cat <<EOF > "$PKG_DIR/usr/share/doc/$PKG_NAME/README"
# $PKG_NAME Compiler

This is the $PKG_NAME compiler for the Vishnu language.

## Usage
\`\`\`
unn <input.xyz>
\`\`\`
EOF
chmod 644 "$PKG_DIR/usr/share/doc/$PKG_NAME/README"

# 7. Copy the binary into the package structure
echo "Copying compiled binary to package structure..."
cp build/unn "$PKG_DIR/usr/bin/"
chmod 755 "$PKG_DIR/usr/bin/unn"

# 8. Build the .deb file
echo "Running dpkg-deb to build the package..."
DEB_FILE="${PKG_NAME}_\${VERSION}_\${DEB_ARCH}.deb"
dpkg-deb --build "$PKG_DIR" "$DEB_FILE"

echo "Done! Debian package created: $DEB_FILE"
echo "You can install it using: sudo dpkg -i $DEB_FILE"
