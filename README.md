# BloodQuery

A native, MIT-licensed database client built with Blood 0.0.25. Blood owns the desktop interface, application state and SQL generation. A C bridge runs queries on a background thread. SQLite uses the operating system library. Remote drivers load on demand. No browser engine, account, subscription or feature tiers.

![BloodQuery browsing a local demo database](docs/workspace.png)

## Run

Install [Blood](https://github.com/anomalyco/blood) and the [native UI prerequisites for your platform](https://github.com/anomalyco/blood/tree/v0.0.25/pkg/ui). From this directory run

```sh
blood pkg fetch
blood build
./bloodquery
```

On Apple Silicon macOS, run `sh scripts/macos.sh` to produce an ad hoc signed BloodQuery.app. The app opens an ephemeral SQLite demo. Use `./bloodquery --connections` to start with the connection picker.

| Platform | Build status |
|---|---|
| Apple Silicon macOS | Built and rendered locally with Metal. Requires Xcode command line tools. |
| Linux | Source target, untested. Install SQLite development headers and Blood UI's Vulkan, wgpu-native, text and windowing dependencies. Enter SQLite paths manually. |
| Windows x64 | Experimental source target, untested. Requires Blood's Windows tools and the Windows SDK with WinSQLite3. |

## Connect

![Connection chooser](docs/connections.png)

The searchable picker lists 23 engines. SQLite works immediately. BloodQuery downloads missing supported clients on first connection, verifies the archives and caches the libraries per user. ODBC vendor drivers still require setup. See the [connection guide](docs/drivers.md) for platform coverage, cache management, profiles and live test coverage.

## Work with data

Select a table and click a non-key cell to edit it directly. **Save** or Cmd/Ctrl+Enter applies the draft. **Discard** or Escape cancels it. NULL is distinct from an empty string. BloodQuery checks the primary key and original value when writing. One cell can be pending at a time. Primary keys, binary and multiline cells, query results and tables without a reliable key are read-only.

![Inline editing in the Data grid](docs/editing.png)

Inline editing targets SQLite, PostgreSQL, CockroachDB, Greenplum, MySQL, MariaDB, DuckDB, SQL Server and Oracle. Other engines use their native command field for writes where supported. The plus buttons for new rows and tables still prepare SQL. Use Structure and Index to inspect metadata. Use Cmd/Ctrl+T to open the command field and Cmd/Ctrl+Enter to run a statement. Commands can commit changes immediately. Saved queries, history and recently opened SQLite files last for the session.

## Performance and tests

```sh
blood test
blood check
blood lint
blood build
sh scripts/test-driver.sh
```

The last command uses a temporary SQLite file and a million-row in-memory fixture. It reports the time inside the worker for 101 indexed reads of 101 rows each, followed by a deep OFFSET query. These measurements exclude thread startup, scheduling, UI updates and disk latency. SQLite browsing uses seek pagination for unsorted, unfiltered tables with a leading integer rowid primary key. Other views use OFFSET. Concurrent edits can change page boundaries.

The grid draws up to 100 rows per page. A manual result preview is bounded by 10,000 rows, 65,536 cells including headers, and 4 MiB of display text. Narrow large queries with WHERE and LIMIT. These limits protect the preview and do not limit work on the database server. Large values, NULL and binary data are displayed as text or placeholders. Do not use the preview for lossless export.

## Scope

This is an early independent implementation. Outstanding work includes live validation for more drivers, multiple concurrent tabs, batch editing, a credential manager, import/export, SSH tunnels, cancellation, a multiline SQL editor and release builds tested on Windows and Linux. There is no claim of TablePlus compatibility or performance parity.

The project license is in LICENSE. Blood and bundled dependency notices are in notices/.

## macOS distribution

Run `sh scripts/release-macos.sh --dry-run` to test packaging and local signing without contacting Apple. For distribution, install a Developer ID Application identity with its private key in the login keychain and run `xcrun notarytool store-credentials BloodQuery` interactively. Keep credentials outside this repository. Set `BQ_NOTARY_PROFILE` to select another keychain profile or `BQ_SIGN_ID` to select a specific Developer ID Application fingerprint.

Run `sh scripts/release-macos.sh` to sign, notarize, staple and verify an Apple Silicon ZIP under `dist/`. The hardened runtime allows third-party native database libraries via the library validation exception. Use `--publish` to additionally upload the verified ZIP and checksum to the existing GitHub release matching the package version. This requires a clean checkout and matching tagged application sources. Update the release notes to identify the notarized download after publication.
