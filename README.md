UxPlaySwift
===========

A Swift package wrapper of [UxPlay](https://github.com/FDH2/UxPlay) library.

This Swift package uses following dependencies.

- Uses [OpenSSL-Package](https://github.com/krzyzanowskim/OpenSSL-Package) for OpenSSL.
- Uses `CoreFoundation` wrapper instead of libplist.

This verison of UxPlay also has slighly modified version of API for DNSSD
that can specify `iface` for localhost only streaming.
