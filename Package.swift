// swift-tools-version: 6.3
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

let package = Package(
    name: "UxPlay",
    platforms: [
        .iOS(.v12),
        .macOS(.v10_15),
        .tvOS(.v12),
        .watchOS(.v8),
        .custom("xros", versionString: "1.3")
    ],
    products: [
        .library(
            name: "UxPlay",
            targets: [
                "UxPlay",
            ]
        ),
    ],
    dependencies: [
        .package(url: "https://github.com/krzyzanowskim/OpenSSL-Package.git", from: "3.6.0"),
    ],
    targets: [
        .target(
            name: "plist"
        ),
        .target(
            name: "UxPlay",
            dependencies: [
                .target(name: "plist"),
                .product(name: "OpenSSL", package: "OpenSSL-Package"),
            ],
            exclude: [
                "CMakeLists.txt",
                "playfair/CMakeLists.txt",
                "playfair/LICENSE.md",
                "llhttp/CMakeLists.txt",
                "llhttp/LICENSE-MIT",
            ],
            cSettings: [
                .define("OPENSSL_API_COMPAT", to: "0x10101000L"),
                .define("NOHOLD", to: "1"),
                .define("PLIST_210", to: "1"),
                .define("PLIST_230", to: "1"),
                .unsafeFlags([
                    "-Wno-deprecated-declarations",
                    "-Wno-unused-function",
                    "-Wno-shorten-64-to-32",
                    "-Wno-pointer-sign",
                    "-Wno-incompatible-pointer-types",
                    "-Wno-conditional-uninitialized",
                    "-Wno-int-conversion",
                    "-Wno-unused-variable",
                    "-Wno-unused-but-set-variable",
                    "-Wno-strict-prototypes",
                    "-Wno-documentation",
                    "-Wno-sometimes-uninitialized",
                    "-Wno-unreachable-code",
                ]),
            ]
        ),
    ]
)
