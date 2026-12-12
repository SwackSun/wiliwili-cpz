#!/usr/bin/env bash
set -euo pipefail
support=$(cd "$(dirname "$0")" && pwd -P)
port=$1
previous=$2
commit=$(cat "$support/SOURCE-HEAD")
echo "a23184b1c0ede877f8c274ca004eed51111c6e59e3f2c5add3c4999765eae91b  $previous" | sha256sum --strict -c
old=wiliwili-cpz-v1.6.7
new=wiliwili-cpz-v1.6.8
tar -xzf "$previous"
mkdir "$new"
mv "$old/upstream" "$old/vendor" "$old/build-inputs" "$old/tools" "$old/SOURCE-REVISIONS" "$new/"
sed 's/1\.6\.7/1.6.8/g' "$old/BUILD-RELEASE.md" >"$new/BUILD-RELEASE.md"
git -C "$port" archive "$commit" | tar -xf - -C "$new"
sed -i "1c Port source $commit" "$new/SOURCE-REVISIONS"
test -f "$new/src/lcd-orientation.cpp"
test -x "$new/scripts/build.sh"
tar --sort=name --mtime=@0 --owner=0 --group=0 --numeric-owner --mode=u+rw,go+rX,go-w \
    -I 'gzip -1n' -cf "$new-sources.tar.gz" "$new"
tar -tzf "$new-sources.tar.gz" >source-files.txt
if grep -Eiq '^[^/]+/app/|keymap_(xbox|ps)\.ttf|library/(mongoose|libpdr)/|(^|/)windepth(/|$)' source-files.txt; then exit 1; fi
