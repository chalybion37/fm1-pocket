set -eu
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
mkdir "$dir/sounds"
cp -R . "$dir/sounds/"
ln -s "$PWD/../pocket39" "$dir/pocket39"
cd "$dir/sounds"
node kit-demo.mjs
gcc export.c -o export
./export >seed.bin
node check.mjs
