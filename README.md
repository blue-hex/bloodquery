<img src="docs/brand/bloodquery.svg" width="80" alt="BloodQuery logo">

# BloodQuery

A free, open-source database client built with [Blood](https://blood-lang.org/). Browse tables, edit cells, run and chart SQL, and see how your tables connect, in a native desktop window. SQLite is available immediately. Supported remote clients download on first use.

| Platform | Download | How to run |
|---|---|---|
| macOS Apple Silicon | [DMG](https://github.com/blue-hex/bloodquery/releases/download/v0.2.1/BloodQuery-macOS-arm64.dmg) | Open the signed, notarized disk image and drag BloodQuery to Applications. |
| Windows x64 | [Setup EXE](https://github.com/blue-hex/bloodquery/releases/download/v0.2.1/BloodQuery-Windows-x64-setup.exe) | Run the per-user installer and launch BloodQuery from Start. The Windows installer is unsigned. |
| Linux x64 (Ubuntu 24.04+) | [DEB](https://github.com/blue-hex/bloodquery/releases/download/v0.2.1/BloodQuery-Linux-x64.deb) | In the download folder run `sudo apt install ./BloodQuery-Linux-x64.deb`. |

[Release notes and checksums](https://github.com/blue-hex/bloodquery/releases/tag/v0.2.1) · [Build from source](#build-from-source)

Windows uses Direct3D 12. Linux requires a working Vulkan driver. The Debian package includes the app launcher and renderer.

### Homebrew on Apple Silicon

The [Blue Hex tap](https://github.com/blue-hex/homebrew-tap) installs the signed and notarized macOS preview. Review the [cask](https://github.com/blue-hex/homebrew-tap/blob/HEAD/Casks/bloodquery.rb) before trusting it. Skip the trust line on older Homebrew versions without that command.

```sh
brew tap blue-hex/tap
brew trust --cask blue-hex/tap/bloodquery
brew install --cask blue-hex/tap/bloodquery
```

## A quick look

This walkthrough is made of rendered app views.

![Browse the workspace, chart a query and explore the ER diagram](docs/demo.gif)

### Query on top, data below

Every database opens in one view. Pick a table and its query is already written, with its rows underneath.

![The projects table with its query above the rows](docs/workspace.png)

### ER diagram

See how tables link to each other. Scroll or drag to move, pinch or Ctrl/Cmd + scroll to zoom, and click a table to go to it. It works with SQLite, PostgreSQL, CockroachDB, Greenplum, MySQL and MariaDB. Redshift and DuckDB show the tables without links.

![Tables and relationships in the ER diagram, in dark mode](docs/er-diagram.png)

### Charts

Turn a result into bars or a line without leaving the query.

![A query result shown as a bar chart](docs/chart.png)

### Connections

Group connections in folders, mark them as production, staging or local, and carry on from recent queries.

![Saved connections grouped by folder](docs/connections.png)

## Run on macOS

1. On an Apple Silicon Mac (M-series), download the signed DMG above. The two source archives on GitHub are for developers.
2. Open the DMG, drag **BloodQuery.app** to **Applications**, eject the disk image and open the installed app. The compiled app runs without installing Blood, Python or Homebrew.
3. Start with the built-in SQLite demo. Select **projects**, double-click a name, edit it and press **Save change**. The demo resets when you quit.
4. To keep changes, press **+** beside the database tabs, choose **SQLite**, then **New database…** or **Choose file…** for an existing one. For remote connections, see the [driver guide](docs/drivers.md).

Blue Hex Software Private Limited signed this preview with Developer ID. Apple notarized the app, and the download includes the stapled notarization ticket. Use a test database or read-only credentials when exploring live connections.

## Working with data

- **One view.** The query sits above **Results**, **Chart**, **Schema**, **Indexes** and **ER diagram**. Switching between them keeps your results. **Expand** gives the lower half the whole page.
- **Tables.** Sorting, filtering and paging rewrite the table's query. Text you typed yourself is never overwritten. While the editor still holds the table's own query, its cells can be edited.
- **Queries.** **+ New query** opens an empty query in a new tab. With text selected, only the selection runs. **Save** keeps a query under a name, and **History** lists what ran.
- **Several databases.** Each open database has its own tab and its own connection, so a slow query in one does not block another. Cmd/Ctrl+K searches tables, saved queries and connections in all of them.
- **Navigate.** Use the arrow keys to move the selection. ↑ and ↓ continue across pages. On wide tables, pan with a trackpad, Shift + wheel or the bottom scrollbar. Save or discard a changed cell before navigating away.
- **Filter.** Press **Filter**, choose a column or **Any column**, select an operator and enter a value. Add rules and choose **AND** or **OR**, then apply. Contains, Starts with and Ends with treat % and _ literally. Use LIKE for wildcards.
- **Appearance.** Use the sun or moon button for light or dark. The choice is remembered. The first launch follows macOS.
- **Export.** Choose **Export** and a new filename. On macOS and Windows you can browse for a destination. On Linux enter a full path. Existing files are never overwritten. CSV offers optional headers and a formula guard that prefixes formula-like values with an apostrophe. Disable it only for trusted data when exact text is needed. JSON keeps non-null values as strings and requires unique column names.

### Shortcuts

Use Cmd on macOS and Ctrl on Windows and Linux.

| Keys | Action |
|---|---|
| Cmd/Ctrl + Enter | Run the query, or save the cell being edited |
| Cmd/Ctrl + . | Stop |
| Cmd/Ctrl + T | New query |
| Cmd/Ctrl + S | Save the query |
| Cmd/Ctrl + Shift + F | Format the SQL |
| Cmd/Ctrl + K | Search everything |
| Cmd/Ctrl + F | Filter the table |
| Cmd/Ctrl + E | Export |
| Cmd/Ctrl + B, Cmd/Ctrl + I | Show or hide the sidebar, or the row details |
| Cmd/Ctrl + +, −, 0 | Zoom the ER diagram in, out or to fit |
| Cmd/Ctrl + 1 to 9 | Switch database |

CSV and JSON can export one selected record, the current page or all rows of a loaded SQL result. For SQLite, PostgreSQL and MySQL-family table connections, the filter builder and full-table export run on the database. These tables also support SQL INSERT output. Full exports include applied filters and sorting and fetch 100 rows at a time. Concurrent writes or unstable ordering on tables without a key may change results between pages. Stopping an export or a write error can leave an incomplete file. Export uses displayed values, including binary placeholders, and is unsuitable for a database backup.

## Build from source

BloodQuery uses **Blood 0.0.25** and the dependencies pinned in `package.lock`. There is no Intel Mac build.

### macOS and Linux prerequisites

- **Apple Silicon macOS** — Install Xcode Command Line Tools 16.3 or newer with `xcode-select --install` if missing. Full Xcode is only needed for distribution tools.
- **Linux** — Install Git, curl, Clang 19 or newer, SQLite development headers, a Vulkan driver and development packages for Wayland, XCB, xkbcommon, FreeType, HarfBuzz and Fontconfig. Install **wgpu-native v29** and follow [Blood’s Linux UI setup](https://github.com/anomalyco/blood/tree/v0.0.25/pkg/ui#linux-install-wgpu-native-outside-the-system-search-paths) before building. A headless build can pass tests but fail to open a window if the renderer is missing.

If you need the compiler, download the [Blood installer](https://blood-lang.org/install.sh), review it and install the pinned version.

```sh
curl -fsSL https://blood-lang.org/install.sh -o blood-install.sh
sh blood-install.sh --version 0.0.25
export PATH="$HOME/.blood/bin:$PATH"
blood version
```

### Build and run on macOS or Linux

```sh
git clone https://github.com/blue-hex/bloodquery.git
cd bloodquery
blood pkg fetch
blood build
./bloodquery
```

Run `./bloodquery --connections` to open the connection picker directly. On Linux, enter an absolute path for SQLite files. After editing source files, run `blood build` again.

On macOS you can also build a local, ad hoc signed app bundle without an Apple Developer account. From the repository root run

```sh
sh scripts/macos.sh
open ./BloodQuery.app
```

### Build and run on Windows x64 (experimental)

Install Git for Windows, LLVM with Clang and LLD, Visual Studio Build Tools with the Desktop development with C++ workload, and a Windows 10 or 11 SDK with WinSQLite3. Follow [Blood’s Windows installation guide](https://github.com/anomalyco/blood/blob/v0.0.25/docs/windows-bootstrap.md) using the [0.0.25 Windows x64 compiler ZIP](https://github.com/anomalyco/blood/releases/download/v0.0.25/blood-0.0.25-windows-x86_64.zip). Open x64 Developer PowerShell with `blood` on your PATH.

```powershell
blood version
git clone https://github.com/blue-hex/bloodquery.git
Set-Location bloodquery
& "$env:ProgramFiles\Git\bin\bash.exe" scripts/build-windows.sh
.\BloodQuery.exe
```

Blood 0.0.25 rejects inline assembly in the Windows SDK headers when compiling the desktop UI as an external package. The script stages the verified dependencies as local packages in a temporary workspace and runs the BloodQuery tests before building.

## Desktop releases

Each new release has three downloads. The version is in the release tag, not in the filenames.

| Platform | Download | Built by |
|---|---|---|
| macOS Apple Silicon | `BloodQuery-macOS-arm64.dmg` | Blue Hex, signed and notarized locally |
| Windows x64 | `BloodQuery-Windows-x64-setup.exe`, installs for the current user without administrator rights | GitHub Actions |
| Linux x64 | `BloodQuery-Linux-x64.deb` for Ubuntu 24.04 or newer, install with `sudo apt install ./BloodQuery-Linux-x64.deb` | GitHub Actions |

The [Desktop releases workflow](https://github.com/blue-hex/bloodquery/actions/workflows/desktop.yml) runs when a GitHub release is published. It checks out the release tag on native runners, checks the dependency lock and runs the application tests and SQLite fixture. It then installs, launches and removes the Windows and Linux installers and uploads each one that passes. Existing assets are never overwritten. The macOS app is built and smoke-tested, but never uploaded. No Apple credentials are used.

If one platform fails or GitHub has no free runner, the other is still published. Open the run and choose **Re-run failed jobs** to add the missing installer. Pull requests that change packaging run the same builds without publishing.

To test an existing tag, choose **Run workflow**, enter the tag and leave **Publish** unchecked. To add the installers to a release, enable publishing. The tag must match the version in `package.blood` and be later than v0.1.2.

## Connect

![New connection form filled in from a pasted URL](docs/new-connection.png)

The picker lists 23 engines. Paste a connection URL to fill in the form, or type the details. **Test connection** tries them before saving. SQLite works immediately. BloodQuery downloads missing supported clients on first connection, verifies the archives and caches the libraries per user. ODBC vendor drivers still require setup. See the [connection guide](docs/drivers.md) for platform coverage, cache management, profiles and live test coverage.

Connections, saved queries and history are stored in `~/.bloodquery/workspace.json`, readable only by you. Passwords are never written there. On macOS they are kept in the keychain. On Windows and Linux they last until you quit. Turn on **Preview changes** for a connection to see the SQL and confirm it first. Only a single statement that is clearly a plain read runs without asking. Several statements at once, unfamiliar functions and most PRAGMAs always ask. A view or operator can still have effects of its own, so use a read-only account when nothing may be written.

## Edit cells

Double-click a non-key cell, or select it and press Enter. **Save change** or Cmd/Ctrl+Enter applies the draft. **Discard** or Escape cancels it. NULL is distinct from an empty string. BloodQuery checks the primary key and original value when writing. One cell can be pending at a time. Primary keys, binary and multiline cells, results of typed queries and tables without a reliable key are read-only.

![Inline editing in the Results grid](docs/editing.png)

Inline editing targets SQLite, PostgreSQL, CockroachDB, Greenplum, MySQL, MariaDB, DuckDB, SQL Server and Oracle. Other engines use their native command field for writes where supported. **New row** and the menu for new tables prepare SQL for you to run. Commands can commit changes immediately.

## Updates

BloodQuery asks GitHub for new releases when it starts and every six hours. When there is one, it is offered in the bottom bar with **Skip** and **What's new**. On macOS, **Install** downloads the disk image and replaces the app only if the checksum matches and the app carries Blue Hex's Developer ID signature and notarization. On Windows and Linux the button opens the release page. Nothing about you or your databases is sent.

## Performance and tests

On an Apple M5 Mac, v0.1.1 took a median **210 ms** to show a window across 11 warm launches. Median process RSS two seconds later was **107 MiB** with the built-in SQLite demo. [Method, raw results and reproduction steps](docs/benchmarks/README.md).

Run these from the repository root after building. The final shell script is for macOS and Linux only.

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

This is an early independent implementation. Outstanding work includes live validation for more drivers, batch editing, password storage on Windows and Linux, data import, lossless backups, SSH tunnels and stopping queries on MySQL. There is no claim of TablePlus compatibility or performance parity.

The project license is in LICENSE. Blood and bundled dependency notices are in notices/. Interface icons are from [Lucide](https://lucide.dev) (notices/lucide.txt). Database logos belong to their owners and are used only to identify each engine.

## App icons

The vector logo is in [docs/brand/bloodquery.svg](docs/brand/bloodquery.svg). The Linux launcher uses it directly. Run `sh scripts/icons.sh` on macOS after updating the 1024px PNG to regenerate the Mac and Windows icon files in `assets/`. Run `python3 scripts/logos.py` with Pillow to compile the same PNG into the workspace. Add `--engines` to refresh the engine logos from `assets/engines`. `scripts/icons.py` rebuilds the interface icons from a copy of Lucide. Use the packaged Mac app to see the Dock and Finder icon.

## macOS distribution

Run `sh scripts/release-macos.sh --dry-run` to test packaging and local signing without contacting Apple. For distribution, install a Developer ID Application identity with its private key in the login keychain and run `xcrun notarytool store-credentials BloodQuery` interactively. Keep credentials outside this repository. Set `BQ_NOTARY_PROFILE` to select another keychain profile or `BQ_SIGN_ID` to select a specific Developer ID Application fingerprint.

Run `sh scripts/release-macos.sh` to sign, notarize, staple and verify both the Apple Silicon app and its disk image locally. The installer is saved as `dist/v<version>/BloodQuery-macOS-arm64.dmg`. The hardened runtime allows third-party native database libraries via the library validation exception. Use `--publish` to additionally upload the verified DMG to the existing GitHub release matching the package version. This requires a clean checkout and matching tagged application sources. Copy the SHA-256 value from the local `.sha256` file into the release notes alongside the download link.
