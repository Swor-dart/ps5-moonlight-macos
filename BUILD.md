# Build the macOS source edition

Use separate, clean checkouts for the three upstream projects. The patches have passed an application check against the files at these revisions. A complete build from an empty machine, including libchiaki, app packaging, first-run permissions and pairing, still needs independent verification.

| Checkout | Revision |
| --- | --- |
| [Veyra for macOS](https://github.com/FijshH/Veyra-macOS) | `9be2eac7050977c8ddc12c9ccf98b9b755560b19` |
| [Sunshine](https://github.com/SunshineStream/Sunshine) | `17f39afe6aa9d48ad3d977e99d6462a20236e592` |
| [chiaki-ng](https://github.com/chiaki-ng/chiaki-ng) | `43728af2e639fecb8a7af1cd68c29820a40de973` |

Run the examples in one shell from the root of this integration. Set `veyra_src`, `sun_src` and `chiaki_src` to the absolute paths of the respective checkouts. Check out each revision before initializing its required submodules. Use Xcode with Metal support, Swift 6.2 or newer, CMake, Ninja and the build dependencies listed by the pinned upstreams. Sunshine's web UI uses Node.js and npm. chiaki-ng's nanopb generator needs a Python environment with protobuf.

```sh
root="$PWD"
git -C "$veyra_src" apply --check "$root/veyra-zh-Hans/veyra-current.patch"
git -C "$veyra_src" apply "$root/veyra-zh-Hans/veyra-current.patch"
git -C "$sun_src" apply --check "$root/sunshine-ps5/sunshine.patch"
git -C "$sun_src" apply "$root/sunshine-ps5/sunshine.patch"
```

## Veyra

Build the patched Swift package. Use the application packaging steps in the pinned upstream script to create the bundle, including its Info.plist, shader and SwiftPM resources. The same script also contains an optional OBS installation step. Only the Veyra app is needed here. Set `veyra_app` to the path of the newly built app. Use a fresh destination under `build/`. [Pinned packaging script](https://github.com/FijshH/Veyra-macOS/blob/9be2eac7050977c8ddc12c9ccf98b9b755560b19/macos/build-all.sh)

```sh
swift build --package-path "$veyra_src/macos/VeyraMac" -c release --arch arm64
# After assembling the upstream app bundle
mkdir -p "$root/build"
ditto "$veyra_app" "$root/build/Veyra.app"
app="$root/build/Veyra.app"
ditto "$root/veyra-zh-Hans/zh-Hans.lproj" "$app/Contents/Resources/zh-Hans.lproj"
plutil -replace CFBundleDevelopmentRegion -string zh-Hans "$app/Contents/Info.plist"
codesign --force --sign - "$app"
codesign --verify --deep --strict "$app"
```

## libchiaki and Sunshine

```sh
cmake -S "$chiaki_src" -B "$chiaki_src/build-ps5" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DCURL_USE_SECTRANSP=ON \
  -DCHIAKI_ENABLE_GUI=OFF -DCHIAKI_ENABLE_CLI=OFF -DCHIAKI_ENABLE_TESTS=OFF \
  -DCHIAKI_ENABLE_FFMPEG_DECODER=OFF -DCHIAKI_ENABLE_STEAMDECK_NATIVE=OFF
cmake --build "$chiaki_src/build-ps5" --target chiaki-lib
chiaki_lib="$chiaki_src/build-ps5/lib/libchiaki.dylib"
cmake -S "$sun_src" -B "$sun_src/build-ps5" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_DOCS=OFF -DSUNSHINE_ENABLE_TRAY=OFF \
  -DSUNSHINE_BUILD_HOMEBREW=OFF -DSUNSHINE_PS5_MODULE_DIR="$root/sunshine-ps5" \
  -DCHIAKI_INCLUDE_DIR="$chiaki_src/lib/include" \
  -DCHIAKI_CONFIG_INCLUDE_DIR="$chiaki_src/build-ps5/lib/include" \
  -DCHIAKI_LIBRARY="$chiaki_lib"
cmake --build "$sun_src/build-ps5" --target web-ui
cmake --build "$sun_src/build-ps5" --target sunshine ps5-pair
```

Set `sun_app` and `pair_bin` to the resulting Sunshine.app and ps5-pair executable. Stage into a fresh output directory. Inspect the staged executable and all dylibs with `otool -L`, including dependencies already expressed as `@loader_path`, and check that each dependency resolves inside the bundle or to a macOS system library.

```sh
python3 scripts/bundle-sunshine.py "$sun_app" "$chiaki_lib" "$pair_bin" \
  "$root/sunshine-ps5/Sunshine.app"
codesign --verify --deep --strict "$root/sunshine-ps5/Sunshine.app"
```

## Optional Mac desktop mode

The `开始Mac串流.command` and `停止Mac串流.command` entry points use the same bundled Sunshine executable as PS5 mode with separate `sunshine-ps5/sunshine-mac.conf` and `apps-mac.json`. The launch wrapper passes the absolute application list path and rejects a running different mode; both modes share the original lock and port. No source patch beyond the existing PS5 backend is needed. Check the launch log for `keyboard = enabled`, `mouse = enabled`, `controller = disabled`, `gamepad_driver = none`, then test the real Moonlight client and confirm the original PS5 mode is still available after stopping.

## Offline test and first connection

The controller test uses synthetic keys, a documentation-only console address and a substitute transport. It needs the pinned chiaki-ng headers and generated config header. It can run before pairing.

```sh
mkdir -p "$root/build"
clang++ -std=c++17 -pthread -Wall -Wextra \
  -I "$chiaki_src/lib/include" -I "$chiaki_src/build-ps5/lib/include" \
  sunshine-ps5/ps5_session.cpp sunshine-ps5/session_test.cpp -o build/ps5-session-test
./build/ps5-session-test
```

For a real console, enable Remote Play and obtain a fresh eight-digit link code on the PS5. Set `console_ipv4` locally to the console's LAN address and run the following command in Terminal. Enter the account ID (eight little-endian bytes encoded in Base64) and link code at the hidden prompts. The tool stores its profile privately and refuses to overwrite an existing one. Leave `PS5_PAIR_LOG` unset during normal pairing. Return to the README for Moonlight's separate pairing step. To wake from rest mode, enable network access and network wake on the console.

```sh
./sunshine-ps5/Sunshine.app/Contents/MacOS/ps5-pair "$console_ipv4"
```
