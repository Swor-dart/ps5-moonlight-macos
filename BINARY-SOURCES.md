# Sources and licenses for v0.1.2

v0.1.2 updates the host configuration. Both apps and all bundled libraries are byte-for-byte identical to the v0.1.1 binaries documented below. [Current integration source and configuration](https://github.com/Swor-dart/ps5-moonlight-macos/tree/v0.1.2). The Mac deployment target of Sunshine and ps5-pair is macOS 27.2. The executables are ad-hoc signed.

## Host applications and controller backend

- [Integration source, patches, scripts and build instructions](https://github.com/Swor-dart/ps5-moonlight-macos/tree/v0.1.1). Apply the patches to the revisions below. The original app notices are in the Veyra bundle and the license texts are in the licenses folder.
- [Veyra for macOS, 9be2eac](https://github.com/FijshH/Veyra-macOS/tree/9be2eac7050977c8ddc12c9ccf98b9b755560b19), GPLv3. See its THIRD_PARTY_NOTICES.md.
- [Sunshine, 17f39afe](https://github.com/SunshineStream/Sunshine/tree/17f39afe6aa9d48ad3d977e99d6462a20236e592), GPLv3. Fetch the submodules at the revisions in that commit. The CMake package-lock.cmake and npm lockfile pin native and web dependencies.
- [libchiaki, 43728af2](https://github.com/chiaki-ng/chiaki-ng/tree/43728af2e639fecb8a7af1cd68c29820a40de973), AGPL-3.0-only with the upstream OpenSSL exception. This release reuses the previously built shared library. Its revision comes from the project's build record. Initialize the pinned submodules when building from Git.
- [Sunshine codec build recipes, patches and source revisions](https://github.com/LizardByte/build-deps/tree/v2026.1017.131201) and [libvirtualhid library](https://github.com/LizardByte/libvirtualhid/tree/dd8153df338c6fb399ea4a048fa97b4c536f12a0). Only the MIT library is linked here. The macOS broker is distributed separately by its upstream.
- [Dynamic library source archives](https://github.com/Swor-dart/ps5-moonlight-macos/releases/download/v0.1.1/dylib-sources.zip). The archive includes chiaki-ng and the five source tarballs listed below. The fixed Git trees provide access to the submodules.

## Bundled dynamic libraries

The table records the license, upstream source and source archive SHA-256. Each Homebrew library's Mach-O UUID matches the indicated build. The bundle adjusts load paths and code signatures.

| Library | Source and version | License | Source SHA-256 |
| --- | --- | --- | --- |
| libcrypto.4.dylib, libssl.4.dylib | [openssl@4/4.1.0](https://github.com/openssl/openssl/releases/download/openssl-4.1.0/openssl-4.1.0.tar.gz) | Apache-2.0 | 50c17baf54cb008f6ce42d50deb4b28050a1aad711636cabd4b241c7e90cc2fd |
| libevent-2.1.7.dylib | [libevent/2.1.13_1](https://github.com/libevent/libevent/releases/download/release-2.1.13-stable/libevent-2.1.13-stable.tar.gz) | BSD-3-Clause | f7e9383b8c0baa81b687e5b5eecc01beefaf1b19b64151d95ed61647fe7a315c |
| libjson-c.5.dylib | [json-c/0.19](https://s3.amazonaws.com/json-c_releases/releases/json-c-0.19.tar.gz) | MIT | 37ad0249902e301bd9052bf712e511fcc6acff4ecaad4b5900aad9ce564e26de |
| libminiupnpc.21.dylib | [miniupnpc/2.3.5](https://github.com/miniupnp/miniupnp/releases/download/miniupnpc_2_3_5/miniupnpc-2.3.5.tar.gz) | BSD-3-Clause | b9a1e57233216c5f62572de6d628e73e910f50cdb71e9c0eb89b169ce154d256 |
| libopus.0.dylib | [opus/1.6.1](https://ftp.osuosl.org/pub/xiph/releases/opus/opus-1.6.1.tar.gz) | BSD-3-Clause | 6ffcb593207be92584df15b32466ed64bbec99109f007c82205f0194572411a1 |
| libchiaki.dylib | [chiaki-ng 43728af2](https://github.com/chiaki-ng/chiaki-ng/tree/43728af2e639fecb8a7af1cd68c29820a40de973) | AGPL-3.0-only with OpenSSL exception | 5a499bf9d300d3de274405053eb16516a3c79b3d5d532e44782a5e78b3f439ce |

## Additional source trees

- https://github.com/streetpea/jerasure/tree/505ccb4bc69eee8d7ea40a6089a056b99671134f
- https://github.com/streetpea/gf-complete/tree/fa54a4670a5705c84abf6c24b92b0cd479625478
- https://github.com/nanopb/nanopb/tree/160d4f09e5fabb2b66aa2dea32d4f38ace2c4b3f
- https://github.com/curl/curl/tree/75a2079d5c28debb2eaa848ca9430f1fe0d7844c
- https://github.com/FFmpeg/FFmpeg/tree/946fcce07b6dcd0331c8cc609192aeff5e1924f8
- https://github.com/LizardByte-infrastructure/x264/tree/b35605ace3ddf7c1a5d67a2eb553f034aef41d55
- https://github.com/LizardByte-infrastructure/x265_git/tree/1d117bed4747758b51bd2c124d738527e30392cb
- https://github.com/LizardByte-infrastructure/SVT-AV1/tree/9292ec8e32bce26f781f277ec8739b53426c4300
- https://github.com/michaeltyson/TPCircularBuffer/tree/cc520397504bb72bc6df79ff03eb72988a6dc50d
- https://github.com/LizardByte-infrastructure/Simple-Web-Server/tree/546895a93a29062bb178367b46c7afb72da9881e
- https://github.com/moonlight-stream/moonlight-common-c/tree/b4ee1cea3d19e13c0b37c26585e6b1ee174effcb
- https://github.com/boostorg/boost/tree/boost-1.92.0
